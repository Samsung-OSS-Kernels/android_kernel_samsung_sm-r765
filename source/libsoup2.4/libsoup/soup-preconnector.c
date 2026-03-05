/* -*- Mode: C; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * soup-preconnector.c
 *
 * Copyright (C) 2012 Samsung Electronics
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public License
 * along with this library; see the file COPYING.LIB.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */

//#define PROFILE_PRECONNECTION

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <string.h>
#include <time.h>

#include "soup-preconnector-private.h"

#include "soup-connection.h"
#include "soup-profiler.h"
#include "soup-session-async.h"
#include "soup-session-feature.h"
#include "soup-session-private.h"
#include "soup-uri.h"
#include "TIZEN.h"
#if ENABLE (TIZEN_ADAPTIVE_HTTP_TIMEOUT)
#include "soup-adaptive-timeout-private.h"
#endif
#define SOUP_PRECONNECTION_FILE "soup.preconnection"
#define SOUP_PRECONNECTION_DELEGATE_TIMEOUT 3

#define SOUP_PRECONNECTION_ENTRIES_FORMAT "(sqqu)"
#define SOUP_PRECONNECTION_DELEGATES_FORMAT "(squua" SOUP_PRECONNECTION_ENTRIES_FORMAT ")"
#define SOUP_PRECONNECTION_VARIANT_FORMAT "(a" SOUP_PRECONNECTION_DELEGATES_FORMAT ")"

#define MAX_ENTRY_HISTROY 15
#define MAX_PRECONNECTION_AT_ONCE (MAX_ENTRY_HISTROY+5)
#define MAX_DUPLICATED_REQ_PER_ENTRY 3

static SoupSessionFeatureInterface *soup_preconnector_default_feature_interface;
static void soup_preconnector_session_feature_init (SoupSessionFeatureInterface *feature_interface, gpointer interface_data);

static const char *well_known_delegate_uri_table[] = {
		"http://en.wikipedia.org/wiki/Main_Page",
		"http://cc.naver.com/cc?a=fot.gopc&r=&i=&m=1&nsc=Mtop.all&u=http%3A%2F%2Fwww.naver.com%2F%3Fmobile",
		"http://www.naver.com/?mobile",
		NULL
};

static const char *blacklist_entry_host_table[] = {
		"wap2.samsungmobile.com",
		NULL
};

typedef struct {
	SoupURI         *uri;
	char            *str_uri;
	guint16         hit_count;
	guint16         duplicated_req_count;
	guint32         last_time_stamp;
	SoupPreconnectorNotifyType notify_type;
} SoupPreconnectorEntry;

typedef struct {
	char            *str_uri;
	guint16         hit_count;
	guint32         prev_time_stamp;
	guint32         last_time_stamp;
	GSList          *entries; /* data: SoupPreconnectorEntry */

	time_t          unused_timeout;
} SoupPreconnectorDelegate;

typedef struct {
	SoupURI                 *uri;
	SoupConnection          *conn;
	SoupPreconnector        *preconnector;
	gulong                  handler_id_for_closed;
	gulong                  handler_id_for_state_changed;
#ifdef PROFILE_PRECONNECTION
	ProfileEntry            *profile_entry;
	struct timeval          requested_time;
#endif
} SoupPreconnection;

struct _SoupPreconnectorPrivate {
	char                    *preconnection_dir;
	SoupSession             *session;

	guint                   preconnected_count;
	GHashTable              *connecting_hosts; /* key: host string, value: preconnected connection count */

	SoupPreconnectorDelegate        *cur_delegate;
	SoupPreconnectorDelegate        *old_delegate;
	GHashTable                      *delegates; /* key: string, value: SoupPreconnectionDelegate */

	GHashTable                      *well_known_delegate_uries; /* key: string, value: int This is temporary solution to distinguish delegate uri */
	GHashTable                      *blacklist_entry_hosts; /* key: string, value: int This is temporary solution to distinguish delegate uri */

#ifdef PROFILE_PRECONNECTION
	GSList                   *profile; /* data : PreconnectionProfile */
#endif
};

enum {
	PROP_0,
	PROP_PRECONNECTION_DIR
};

#define SOUP_PRECONNECTOR_GET_PRIVATE(o) (G_TYPE_INSTANCE_GET_PRIVATE ((o), SOUP_TYPE_PRECONNECTOR, SoupPreconnectorPrivate))

#ifdef PROFILE_PRECONNECTION
static void print_log_profile (SoupPreconnectorDelegate *delegate);
#endif

static void preconnection_state_changed (SoupConnection *conn, GParamSpec *pspec, gpointer user_data);
static void preconnection_closed (SoupConnection *conn, gpointer user_data);
static void got_preconnection (SoupConnection *conn, guint status, gpointer user_data);
static SoupPreconnection *preconnect(SoupPreconnector *preconnector, SoupURI *uri);

static char *get_key_for_entry (SoupURI *uri);
gint compare_entry_priority (gconstpointer a, gconstpointer b, gpointer user_data);
gint find_entry_with_uri (gconstpointer a, gconstpointer b);

G_DEFINE_TYPE_WITH_CODE (SoupPreconnector, soup_preconnector, G_TYPE_OBJECT,
			 G_IMPLEMENT_INTERFACE (SOUP_TYPE_SESSION_FEATURE,
						soup_preconnector_session_feature_init))

static void
free_entry (gpointer data)
{
	if (data) {
		SoupPreconnectorEntry *entry = (SoupPreconnectorEntry *)data;
		soup_uri_free (entry->uri);
		g_free (entry->str_uri);
	}
}

static SoupPreconnectorEntry *
new_entry (SoupURI *uri, SoupPreconnectorNotifyType notify_type)
{
	SoupPreconnectorEntry *entry = g_slice_new0 (SoupPreconnectorEntry);

	entry->uri = soup_uri_copy (uri);
	entry->str_uri = get_key_for_entry (uri);
	entry->hit_count = 1;
	entry->duplicated_req_count = 1;
	entry->notify_type = notify_type;
	entry->last_time_stamp = time (NULL);

	return entry;
}

static void
free_delegate (SoupPreconnectorDelegate *delegate)
{
	if (delegate) {
		g_free (delegate->str_uri);
		g_slist_free_full (delegate->entries, free_entry);
	}
}

static SoupPreconnectorDelegate *
new_delegate (char *uri)
{
	SoupPreconnectorDelegate *delegate = g_slice_new0 (SoupPreconnectorDelegate);

	delegate->str_uri = g_strdup (uri);
	delegate->entries = NULL;
	delegate->prev_time_stamp = 0;
	delegate->last_time_stamp = 0;

	return delegate;
}

static void
free_connecting_host (gpointer user_data)
{
	if (user_data) {
		guint *count = (guint *)user_data;
		g_slice_free (guint, count);
	}
}

static void
free_preconnection (SoupPreconnection *preconn)
{
	SoupPreconnectorPrivate *priv;

	if (preconn) {
		soup_uri_free (preconn->uri);
		g_object_unref (preconn->conn);
		g_object_unref (preconn->preconnector);

		priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconn->preconnector);
		g_object_unref (priv->session);
	}
}

static SoupPreconnection *
new_preconnection (SoupURI *uri, SoupConnection *conn, SoupPreconnector *preconnector)
{
	SoupPreconnection *preconn;
	SoupPreconnectorPrivate *priv;

	g_return_val_if_fail ((uri != NULL) && (conn != NULL) && (preconnector != NULL), NULL);

	preconn = g_slice_new0 (SoupPreconnection);

	preconn->uri = soup_uri_copy (uri);
	preconn->conn = g_object_ref (conn);
	preconn->preconnector = g_object_ref (preconnector);

	priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconnector);
	g_object_ref (priv->session);

	return preconn;
}

#ifdef PROFILE_PRECONNECTION
void print_log_profile (SoupPreconnectorDelegate *delegate)
{
	FILE *fd_log;
	GSList *entry_list;
	SoupPreconnectorEntry *entry;

	if (!delegate)
		return;

	fd_log = fopen ("/opt/home/root/preconnection-log-profile.txt", "a");
	if (!fd_log) {
		fprintf (stderr, "[libsoup-profiler] print_log_profile() fail to open log profile\n");
		return;
	}

	fprintf (fd_log, "\n----------------------------------------------------------\n");
	fprintf (fd_log, "[hit][type][req count][delegate][entry]\n");

	entry_list = delegate->entries;
	while (entry_list) {
		entry = entry_list->data;
		fprintf (fd_log, "[%d][%d][%d][%s] %s\n", entry->hit_count,
				entry->notify_type,
				entry->duplicated_req_count,
				delegate->str_uri,
				entry->str_uri);
		entry_list = g_slist_next (entry_list);
	}

	fclose (fd_log);
}
#endif

static void
soup_preconnector_init (SoupPreconnector *preconnector)
{
	SoupPreconnectorPrivate *priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconnector);
	int i = 0;

	priv->session = NULL;
	priv->preconnected_count = 0;
	priv->connecting_hosts = g_hash_table_new_full (g_str_hash, g_str_equal,
						NULL, (GDestroyNotify)free_connecting_host);

	priv->cur_delegate = NULL;
	priv->old_delegate = NULL;
	priv->delegates = g_hash_table_new_full (g_str_hash, g_str_equal,
					     (GDestroyNotify)g_free, (GDestroyNotify)free_delegate);

	/* FIXME temporary code */
	priv->well_known_delegate_uries = g_hash_table_new(g_str_hash, g_str_equal);
	while (NULL != well_known_delegate_uri_table[i]) {
		g_hash_table_insert (priv->well_known_delegate_uries,
				(gpointer)well_known_delegate_uri_table[i],
				GUINT_TO_POINTER (1));
		i++;
	}

	i = 0;
	priv->blacklist_entry_hosts = g_hash_table_new(g_str_hash, g_str_equal);
	while (NULL != blacklist_entry_host_table[i]) {
		g_hash_table_insert (priv->blacklist_entry_hosts,
				(gpointer)blacklist_entry_host_table[i],
				GUINT_TO_POINTER (1));
		i++;
	}

#ifdef PROFILE_PRECONNECTION
	priv->profile = NULL;
#endif
}


static void
soup_preconnector_set_property (GObject *object, guint prop_id,
				const GValue *value, GParamSpec *pspec)
{
	SoupPreconnectorPrivate *priv = SOUP_PRECONNECTOR_GET_PRIVATE (object);

	switch (prop_id) {
	case PROP_PRECONNECTION_DIR:
		priv->preconnection_dir = g_value_dup_string (value);
		break;
	default:
		G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
		break;
	}
}

static void
soup_preconnector_get_property (GObject *object, guint prop_id,
			 GValue *value, GParamSpec *pspec)
{
	SoupPreconnectorPrivate *priv = SOUP_PRECONNECTOR_GET_PRIVATE (object);

	switch (prop_id) {
	case PROP_PRECONNECTION_DIR:
		g_value_set_string (value, priv->preconnection_dir);
		break;
	default:
		G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
		break;
	}
}
static void
soup_preconnector_finalize (GObject *object)
{
	SoupPreconnectorPrivate *priv = SOUP_PRECONNECTOR_GET_PRIVATE (object);

	g_free (priv->preconnection_dir);
	g_hash_table_destroy (priv->connecting_hosts);
	g_hash_table_destroy (priv->delegates);
	g_hash_table_destroy (priv->well_known_delegate_uries);

	G_OBJECT_CLASS (soup_preconnector_parent_class)->finalize (object);
}

static void
soup_preconnector_class_init (SoupPreconnectorClass *preconnector_class)
{
	GObjectClass *gobject_class = (GObjectClass *)preconnector_class;

	g_type_class_add_private (preconnector_class, sizeof (SoupPreconnectorPrivate));

	gobject_class->finalize = soup_preconnector_finalize;
	gobject_class->set_property = soup_preconnector_set_property;
	gobject_class->get_property = soup_preconnector_get_property;

	g_object_class_install_property (gobject_class, PROP_PRECONNECTION_DIR,
					 g_param_spec_string ("preconnection-dir",
							      "Preconnector cache directory",
							      "The directory to store the cache for preconnection files",
							      NULL,
							      G_PARAM_READWRITE | G_PARAM_CONSTRUCT_ONLY));

}

SoupPreconnector *
soup_preconnector_new (const char *preconnection_dir)
{
	return g_object_new (SOUP_TYPE_PRECONNECTOR,
				"preconnection-dir", preconnection_dir,
				NULL);
}

static void
attach (SoupSessionFeature *feature, SoupSession *session)
{
	SoupPreconnector *preconnector = SOUP_PRECONNECTOR (feature);
	SoupPreconnectorPrivate *priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconnector);

	g_return_if_fail (priv != NULL);

	priv->session = session;
	soup_preconnector_default_feature_interface->attach (feature, session);
}

static void
detach (SoupSessionFeature *feature, SoupSession *session)
{
	soup_preconnector_default_feature_interface->detach (feature, session);
}

static void
soup_preconnector_session_feature_init (SoupSessionFeatureInterface *feature_interface,
					gpointer interface_data)
{
	soup_preconnector_default_feature_interface =
		g_type_default_interface_peek (SOUP_TYPE_SESSION_FEATURE);

	feature_interface->attach = attach;
	feature_interface->detach = detach;
}

void
preconnection_state_changed (SoupConnection *conn, GParamSpec *pspec, gpointer user_data)
{
	SoupPreconnection *preconn = (SoupPreconnection *)user_data;

	g_return_if_fail (preconn != NULL);
	g_return_if_fail (preconn->conn == conn);

#ifdef PROFILE_PRECONNECTION
	soup_profiler_insert_connection_state (preconn->profile_entry, preconn->conn, SOUP_PROFILE_CONN_CHANGED);
#endif
}

void
preconnection_closed (SoupConnection *conn, gpointer user_data)
{
	SoupPreconnection *preconn = (SoupPreconnection *)user_data;
	SoupPreconnector *preconnector;
	SoupPreconnectorPrivate *priv;
	guint *preconn_count_per_host;

	g_return_if_fail (preconn != NULL);
	g_return_if_fail (preconn->conn == conn);

	g_signal_handler_disconnect (conn, preconn->handler_id_for_closed);
	g_signal_handler_disconnect (conn, preconn->handler_id_for_state_changed);

	preconnector = preconn->preconnector;
	priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconnector);
	priv->preconnected_count--;

	preconn_count_per_host =
			g_hash_table_lookup (priv->connecting_hosts, soup_uri_get_host (preconn->uri));

	if (preconn_count_per_host) {
		(*preconn_count_per_host)--;

		if ((*preconn_count_per_host) <= 0)
			g_hash_table_remove (priv->connecting_hosts, (gpointer)soup_uri_get_host (preconn->uri));
	}

#ifdef PROFILE_PRECONNECTION
	soup_profiler_insert_connection_state (preconn->profile_entry, preconn->conn, SOUP_PROFILE_CONN_CLOSED);
#endif

	free_preconnection (preconn);
}

void
got_preconnection (SoupConnection *conn, guint status, gpointer user_data)
{
	SoupPreconnection *preconn = (SoupPreconnection *)user_data;

	g_return_if_fail (preconn != NULL);
	g_return_if_fail (preconn->conn == conn);

	preconn->handler_id_for_closed = g_signal_connect (G_OBJECT(conn), "disconnected",
			  G_CALLBACK (preconnection_closed), preconn);

	preconn->handler_id_for_state_changed = g_signal_connect (G_OBJECT(conn), "notify::state",
			  G_CALLBACK (preconnection_state_changed), preconn);

#ifdef PROFILE_PRECONNECTION
	soup_profiler_insert_connection_state (preconn->profile_entry, preconn->conn, SOUP_PROFILE_CONN_CONNECTED);
#endif

	if (soup_connection_has_current_item (conn)) {
		SoupMessageQueueItem *item = soup_connection_get_current_item (conn);
		/* FIXME check async */
		soup_session_async_got_preconnection (conn, status, item);
		return;
	}

	if (status == SOUP_STATUS_OK)
		soup_connection_set_state (conn, SOUP_CONNECTION_IDLE);
	else
		soup_connection_disconnect (conn);
}

SoupPreconnection *
preconnect (SoupPreconnector *preconnector, SoupURI *uri)
{
	SoupPreconnectorPrivate *priv;
	SoupSession *session;
	SoupConnection *conn;
	SoupPreconnection *preconn;

	g_return_val_if_fail (preconnector != NULL, FALSE);
	g_return_val_if_fail (uri != NULL, FALSE);

	priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconnector);
	session = priv->session;

	g_return_val_if_fail (session != NULL, FALSE);

	conn = soup_session_get_connection_with_uri (session, uri);

	if (conn == NULL)
		return NULL;

	if (soup_connection_get_state (conn) != SOUP_CONNECTION_NEW)
		return NULL;

	preconn = new_preconnection(uri, conn, preconnector);
	if (preconn == NULL) {
		g_object_unref (conn);
		return NULL;
	}

#ifdef PROFILE_PRECONNECTION
	gettimeofday (&(preconn->requested_time), NULL);
#endif
	soup_connection_connect_async (conn, NULL, got_preconnection, preconn);

	return preconn;
}

char *
get_key_for_entry (SoupURI *uri)
{
	char *str_uri;
	gchar **splited_str;
	char *key_uri = NULL;

	str_uri = soup_uri_to_string (uri, FALSE);
	splited_str = g_strsplit (str_uri, "?", 2);

	if (splited_str)
		key_uri = g_strdup (*splited_str);

	g_strfreev (splited_str);
	g_free (str_uri);

	return key_uri;
}

gint compare_entry_priority (gconstpointer a, gconstpointer b, gpointer user_data)
{
	SoupPreconnectorEntry *entry_a = (SoupPreconnectorEntry *)a;
	SoupPreconnectorEntry *entry_b = (SoupPreconnectorEntry *)b;
	SoupPreconnectorDelegate *delegate = (SoupPreconnectorDelegate *)user_data;
	gboolean is_entry_a_fresh = FALSE;
	gboolean is_entry_b_fresh = FALSE;

	/* Returns : negative value if a < b; zero if a = b; positive value if a > b. */

	/* bigger hit_count, higher priority */
	if (entry_a->hit_count != entry_b->hit_count)
		return entry_b->hit_count - entry_a->hit_count;

	if (delegate->last_time_stamp <= entry_a->last_time_stamp)
		is_entry_a_fresh = TRUE;

	if (delegate->last_time_stamp <= entry_b->last_time_stamp)
		is_entry_b_fresh = TRUE;

	/* If both entries are hit at last time or neither hit,
	 * the one come earlier has higher priority. */
	if (is_entry_a_fresh == is_entry_b_fresh)
		return entry_a->last_time_stamp - entry_b->last_time_stamp;

	/* If one of entries is not hit last time,
	 * the hit one has higher priority. */
	return entry_b->last_time_stamp - entry_a->last_time_stamp;
}

static void
sort_old_delegate (SoupPreconnector *preconnector)
{
	SoupPreconnectorPrivate *priv;
	SoupPreconnectorDelegate *old_delegate;

	g_return_if_fail (preconnector != NULL);

	priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconnector);
	old_delegate = priv->old_delegate;
	if (old_delegate) {
		old_delegate->entries =
			g_slist_sort_with_data (old_delegate->entries, (GCompareDataFunc)compare_entry_priority, old_delegate);

		if (g_slist_length (old_delegate->entries) > MAX_ENTRY_HISTROY) {
			GSList *max_list = g_slist_nth (old_delegate->entries, MAX_ENTRY_HISTROY);
			GSList *pre_max_list = g_slist_nth (old_delegate->entries, MAX_ENTRY_HISTROY-1);

			pre_max_list->next = NULL;
			g_slist_free_full (max_list, free_entry);
		}

#ifdef PROFILE_PRECONNECTION
		print_log_profile (old_delegate);
#endif
	}
}

static void
set_curent_delegate (SoupPreconnector *preconnector, SoupPreconnectorDelegate *delegate)
{
	SoupPreconnectorPrivate *priv;

	g_return_if_fail (preconnector != NULL);

	priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconnector);
	priv->old_delegate = priv->cur_delegate;
	priv->cur_delegate = delegate;

	if (priv->old_delegate)
		priv->old_delegate->unused_timeout = 0;

	if (delegate) {
		delegate->hit_count++;
		delegate->prev_time_stamp = delegate->last_time_stamp;
		delegate->last_time_stamp = time (NULL);
	}
}

static gboolean
is_delegate_uri (SoupPreconnector *preconnector, SoupURI *uri)
{
	SoupPreconnectorPrivate *priv;
	char *uri_str;
	gpointer found;

	g_return_val_if_fail (preconnector != NULL, FALSE);
	g_return_val_if_fail (uri != NULL, FALSE);

	/* FIXME should return true if delegate URL has path, for example "http://en.wikipedia.org/wiki/Main_Page" */
	if (!strcmp (soup_uri_get_path (uri), "/"))
		return TRUE;

	/* FIXME temp code. can performance down */
	priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconnector);
	uri_str = soup_uri_to_string (uri, FALSE);
	found = g_hash_table_lookup (priv->well_known_delegate_uries, uri_str);
	g_free (uri_str);

	if (found)
		return TRUE;

	return FALSE;
}

static gboolean
should_preconnect (SoupPreconnectorDelegate *delegate, SoupPreconnectorEntry *entry)
{
#if ENABLE (TIZEN_ADAPTIVE_HTTP_TIMEOUT)
	SoupAdaptiveTimeout deadLinkData = {0,};
	deadLinkData.status_code = SOUP_STATUS_NONE;
	deadLinkData.timeout = 0;
	soup_adaptive_timeout_get_dead_link_data(entry->uri->host, &deadLinkData);
	if(deadLinkData.status_code != SOUP_STATUS_NONE)
		return FALSE;
#endif
	if (delegate->hit_count < 3)
		return TRUE;

	if (entry->hit_count < 2) {
		if (entry->last_time_stamp < delegate->prev_time_stamp)
			return FALSE;

		return TRUE;
	}

	if ((gdouble)(entry->hit_count) / (gdouble)(delegate->hit_count) > 0.3)
		return TRUE;

	return FALSE;
}

static void
handle_delegate_uri (SoupPreconnector *preconnector, SoupURI *uri)
{
	SoupPreconnectorPrivate *priv;
	SoupPreconnectorDelegate *delegate;
	SoupPreconnectorEntry *entry;
	char *str_uri;
	guint preconnection_count_at_once = 0;
#ifdef PROFILE_PRECONNECTION
	SoupPreconnection *preconn;
	PreconnectionProfile *profile;
	ProfileEntry *profile_entry;
#endif

	g_return_if_fail (preconnector != NULL);
	g_return_if_fail (uri != NULL);

	priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconnector);

	/* FIXME Redirected delegate URI should be put in same bucket.
	 * For example, "http://amazon.com" and "http://www.amazon.com" should be put in same bucket. */
	str_uri = soup_uri_to_string (uri, FALSE);
	delegate = g_hash_table_lookup (priv->delegates, str_uri);
	if (delegate) {
		GSList *list;
		guint *preconn_count_per_host;
		guint idle_count_per_host;
		int i;

#ifdef PROFILE_PRECONNECTION
		profile = new_profile1 (delegate->str_uri, delegate->hit_count, priv->preconnected_count);
		priv->profile = g_slist_append (priv->profile, profile);
#endif

		set_curent_delegate (preconnector, delegate);
		list = delegate->entries;

		while (list) {
			entry = (SoupPreconnectorEntry *)list->data;

			if (preconnection_count_at_once > MAX_PRECONNECTION_AT_ONCE) {
#ifdef PROFILE_PRECONNECTION
				insert_new_profile_entry (profile, entry->str_uri, entry->hit_count,
						PROFILE_ENTRY_TYPE_NON_CONNECTED, PROFILE_ENTRY_REASON_MAX_CONN);

				list = g_slist_next (list);
				continue;
#else
				break;
#endif
			}

			if (!should_preconnect (delegate, entry)) {
#ifdef PROFILE_PRECONNECTION
				insert_new_profile_entry (profile, entry->str_uri, entry->hit_count,
						PROFILE_ENTRY_TYPE_NON_CONNECTED, PROFILE_ENTRY_REASON_HIT_RATIO);
#endif
				list = g_slist_next (list);
				continue;
			}

			preconn_count_per_host = g_hash_table_lookup (priv->connecting_hosts, soup_uri_get_host (entry->uri));
			if (preconn_count_per_host) {
				idle_count_per_host =
						soup_session_get_idle_connection_for_host (priv->session, entry->uri);

				if (*preconn_count_per_host < idle_count_per_host) {
#ifdef PROFILE_PRECONNECTION
					insert_new_profile_entry (profile, entry->str_uri, entry->hit_count,
											PROFILE_ENTRY_TYPE_NON_CONNECTED, PROFILE_ENTRY_REASON_HOST_IDLE_CONN);
#endif
					list = g_slist_next (list);
					continue;
				}
			}

			for (i = 0; i < entry->duplicated_req_count ; i++) {
#ifdef PROFILE_PRECONNECTION
				if ((preconn = preconnect (preconnector, entry->uri))) {
#else
				if (preconnect (preconnector, entry->uri)) {
#endif
					if (preconn_count_per_host)
						(*preconn_count_per_host)++;
					else {
						preconn_count_per_host = g_slice_new0 (guint);
						*preconn_count_per_host = 1;
						g_hash_table_insert (priv->connecting_hosts,
								(gpointer)soup_uri_get_host (entry->uri),
								preconn_count_per_host);
					}
					priv->preconnected_count++;
					preconnection_count_at_once++;

#ifdef PROFILE_PRECONNECTION
					profile_entry = insert_new_profile_entry (profile, entry->str_uri, entry->hit_count,
											PROFILE_ENTRY_TYPE_CONNECTED, PROFILE_ENTRY_REASON_NONE);

					preconn->profile_entry = ref_profile_entry (profile_entry);
#endif
				}
#ifdef PROFILE_PRECONNECTION
				else {
					insert_new_profile_entry (profile, entry->str_uri, entry->hit_count,
							PROFILE_ENTRY_TYPE_NON_CONNECTED, PROFILE_ENTRY_REASON_MAX_CONN);
				}
#endif
			}

			list = g_slist_next (list);
		}

#ifdef PROFILE_PRECONNECTION
		profile->conn_count_after = priv->preconnected_count;
#endif
	} else {
		delegate = new_delegate (str_uri);
		g_hash_table_insert (priv->delegates, g_strdup (str_uri), delegate);
		set_curent_delegate (preconnector, delegate);
	}

	g_free (str_uri);
	sort_old_delegate(preconnector);

#ifdef PROFILE_PRECONNECTION
	priv->profile = check_and_print_profile (priv->profile);
#endif
}

gint find_entry_with_uri (gconstpointer a, gconstpointer b)
{
	SoupPreconnectorEntry *entry = (SoupPreconnectorEntry *)a;
	char *finding_uri = (char *)b;

	return g_strcmp0 (finding_uri, entry->str_uri);
}

static void
check_delegate_timeout (SoupPreconnector *preconnector)
{
	SoupPreconnectorPrivate *priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconnector);

	if (priv->cur_delegate) {
		if (priv->cur_delegate->unused_timeout &&
				(priv->cur_delegate->unused_timeout < time (NULL))) {
			set_curent_delegate (preconnector, NULL);
			sort_old_delegate(preconnector);
		}
	}
}

static void
update_delegate_timeout (SoupPreconnectorDelegate *delegate)
{
	if (delegate)
		delegate->unused_timeout = time (NULL) + SOUP_PRECONNECTION_DELEGATE_TIMEOUT;
}

static void
log_entry_uri (SoupPreconnector *preconnector, SoupURI *uri, SoupPreconnectorNotifyType notify_type)
{
	SoupPreconnectorPrivate *priv;
	SoupPreconnectorDelegate *delegate;
	SoupPreconnectorEntry *entry;
	GSList *list;

	g_return_if_fail (preconnector != NULL);
	g_return_if_fail (uri != NULL);

	priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconnector);

	/* Temporary code */
	if (g_hash_table_lookup (priv->blacklist_entry_hosts, soup_uri_get_host (uri)))
		return;

	check_delegate_timeout (preconnector);

	delegate = priv->cur_delegate;
	if (delegate) {
		char *str_uri;
		guint *preconn_count_per_host = g_hash_table_lookup (priv->connecting_hosts, soup_uri_get_host (uri));


		if (preconn_count_per_host &&
				(*preconn_count_per_host < soup_session_get_idle_connection_for_host (priv->session, uri)))
			return;

		str_uri = get_key_for_entry (uri);
		list = g_slist_find_custom (delegate->entries,
				str_uri,
				(GCompareFunc)find_entry_with_uri);
		g_free (str_uri);

		if (list) {
			entry = list->data;
			if (entry->last_time_stamp < delegate->last_time_stamp) {
				entry->hit_count++;
				entry->duplicated_req_count = 1;
			} else {
				if (entry->duplicated_req_count < MAX_DUPLICATED_REQ_PER_ENTRY)
					entry->duplicated_req_count++;
			}
			entry->last_time_stamp = time (NULL);
			entry->notify_type = notify_type;
		} else {
			entry = new_entry (uri, notify_type);
			delegate->entries = g_slist_append (delegate->entries, entry);
		}

		update_delegate_timeout (delegate);
	}
}

void
soup_preconnector_notify (SoupSession *session, SoupURI *uri, SoupPreconnectorNotifyType notify_type)
{
	SoupPreconnector *preconnector = NULL;
	gboolean is_preconnection_allowed;
	SoupURI* proxy_uri;

	g_return_if_fail (session != NULL);
	preconnector = (SoupPreconnector *)soup_session_get_feature (session, SOUP_TYPE_PRECONNECTOR);

	g_return_if_fail (preconnector != NULL);

	g_object_get (session, "allow-preconnection", &is_preconnection_allowed, "proxy-uri", &proxy_uri, NULL);
	if (!is_preconnection_allowed)
		return;

	/* This is our policy, not to preconnect if there is proxy. */
	if (proxy_uri)
		return;

	switch (notify_type) {
	case SOUP_PRECONNECTOR_NOTIFY_TYPE_USE_CACHE:
		if (is_delegate_uri (preconnector, uri))
			handle_delegate_uri (preconnector, uri);
		break;

	case SOUP_PRECONNECTOR_NOTIFY_TYPE_CACHE_VALIDATION:
	case SOUP_PRECONNECTOR_NOTIFY_TYPE_LOADING:
		if (is_delegate_uri (preconnector, uri))
			handle_delegate_uri (preconnector, uri);
		else
			log_entry_uri (preconnector, uri, notify_type);

		break;
	}
}

void soup_preconnector_load (SoupPreconnector *preconnector)
{
	SoupPreconnectorPrivate *priv;
	char *filename = NULL;
	char *contents = NULL;
	gsize length;
	GVariant *variant;
	GVariantIter *delegates_iter = NULL;
	GVariantIter *entries_iter = NULL;

	SoupPreconnectorDelegate *delegate;
	char *delegate_str_uri;
	guint16 delegate_hit_count;
	guint32 delegate_prev_time_stamp;
	guint32 delegate_last_time_stamp;

	SoupPreconnectorEntry *entry;
	char *entry_str_uri;
	guint16 entry_hit_count;
	guint16 entry_duplicated_req_count;
	guint32 entry_last_time_stamp;
	guint16 entry_notify_type;
	SoupURI *entry_soup_uri;

	priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconnector);

	filename = g_build_filename (priv->preconnection_dir, SOUP_PRECONNECTION_FILE, NULL);
	if (!g_file_get_contents (filename, &contents, &length, NULL)) {
		g_free (filename);
		g_free (contents);
		return;
	}
	g_free (filename);

	variant = g_variant_new_from_data (G_VARIANT_TYPE (SOUP_PRECONNECTION_VARIANT_FORMAT),
			 (const char *) contents, length, FALSE, g_free, contents);

	g_variant_get (variant, SOUP_PRECONNECTION_VARIANT_FORMAT, &delegates_iter);

	while (g_variant_iter_loop (delegates_iter, SOUP_PRECONNECTION_DELEGATES_FORMAT,
				    &delegate_str_uri, &delegate_hit_count,
				    &delegate_prev_time_stamp,
				    &delegate_last_time_stamp,
				    &entries_iter)) {
		delegate = new_delegate (delegate_str_uri);
		delegate->hit_count = delegate_hit_count;
		delegate->prev_time_stamp = delegate_prev_time_stamp;
		delegate->last_time_stamp = delegate_last_time_stamp;
		delegate->entries = NULL;

		while (g_variant_iter_loop (entries_iter, SOUP_PRECONNECTION_ENTRIES_FORMAT,
					    &entry_str_uri, &entry_hit_count,
					    &entry_duplicated_req_count,
					    &entry_last_time_stamp, &entry_notify_type)) {
			entry_soup_uri = soup_uri_new (entry_str_uri);
			entry = new_entry (entry_soup_uri, entry_notify_type);
			entry->hit_count = entry_hit_count;
			entry->duplicated_req_count = entry_duplicated_req_count;
			entry->last_time_stamp = entry_last_time_stamp;
			delegate->entries = g_slist_append (delegate->entries, entry);
		}

		g_hash_table_insert (priv->delegates, g_strdup (delegate_str_uri), delegate);
	}

	/* frees */
	g_variant_iter_free (delegates_iter);
	g_variant_unref (variant);
}

static void
pack_entry (gpointer data, gpointer user_data)
{
	SoupPreconnectorEntry *entry = (SoupPreconnectorEntry *) data;
	GVariantBuilder *builder = (GVariantBuilder *)user_data;

	g_variant_builder_open (builder, G_VARIANT_TYPE (SOUP_PRECONNECTION_ENTRIES_FORMAT));

	g_variant_builder_add (builder, "s", entry->str_uri);
	g_variant_builder_add (builder, "q", entry->hit_count);
	g_variant_builder_add (builder, "q", entry->duplicated_req_count);
	g_variant_builder_add (builder, "u", entry->last_time_stamp);
	g_variant_builder_add (builder, "q", entry->notify_type);

	g_variant_builder_close (builder);
}

static void
pack_delegate (gpointer key, gpointer value, gpointer user_data)
{
	SoupPreconnectorDelegate *delegate = (SoupPreconnectorDelegate *) value;
	GVariantBuilder *builder = (GVariantBuilder *)user_data;

	g_variant_builder_open (builder, G_VARIANT_TYPE (SOUP_PRECONNECTION_DELEGATES_FORMAT));
	g_variant_builder_add (builder, "s", delegate->str_uri);
	g_variant_builder_add (builder, "q", delegate->hit_count);
	g_variant_builder_add (builder, "u", delegate->prev_time_stamp);
	g_variant_builder_add (builder, "u", delegate->last_time_stamp);

	g_variant_builder_open (builder, G_VARIANT_TYPE ("a" SOUP_PRECONNECTION_ENTRIES_FORMAT));
	g_slist_foreach (delegate->entries, pack_entry, builder);
	g_variant_builder_close (builder); /* "a" SOUP_PRECONNECTION_ENTRIES_FORMAT */

	g_variant_builder_close (builder); /* SOUP_PRECONNECTION_DELEGATES_FORMAT */
}

void soup_preconnector_dump (SoupPreconnector *preconnector)
{
	SoupPreconnectorPrivate *priv;
	char *filename;
	GVariantBuilder builder;
	GVariant *variant;

	priv = SOUP_PRECONNECTOR_GET_PRIVATE (preconnector);

	set_curent_delegate (preconnector, NULL);
	sort_old_delegate(preconnector);

	filename = g_build_filename (priv->preconnection_dir, SOUP_PRECONNECTION_FILE, NULL);

	if (!g_hash_table_size (priv->delegates)) {
		// delete preconnection cache file
		GFile *file = g_file_new_for_path (filename);
		if (file) {
			g_file_delete (file, NULL, NULL);
			g_object_unref (file);
		}
		g_free (filename);
		return;
	}


	g_variant_builder_init (&builder, G_VARIANT_TYPE (SOUP_PRECONNECTION_VARIANT_FORMAT));
	g_variant_builder_open (&builder, G_VARIANT_TYPE ("a" SOUP_PRECONNECTION_DELEGATES_FORMAT));
	g_hash_table_foreach  (priv->delegates, pack_delegate, &builder);
	g_variant_builder_close (&builder);

	/* Serialize and dump */
	variant = g_variant_builder_end (&builder);
	g_variant_ref_sink (variant);
	g_file_set_contents (filename, (const char *) g_variant_get_data (variant),
			     g_variant_get_size (variant), NULL);
	g_free (filename);
	g_variant_unref (variant);
}
