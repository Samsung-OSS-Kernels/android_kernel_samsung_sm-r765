/* -*- Mode: C; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * soup-profiler.c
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

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include "soup-profiler.h"

#include "soup-connection.h"
#include "soup-message-queue.h"
#include "soup-uri.h"

char *
convert_conn_state_to_string (SoupConnectionState state)
{
	switch (state) {
	case SOUP_CONNECTION_NEW:
		return "SOUP_CONNECTION_NEW";

	case SOUP_CONNECTION_CONNECTING:
		return "SOUP_CONNECTION_CONNECTING";

	case SOUP_CONNECTION_IDLE:
		return "SOUP_CONNECTION_IDLE";

	case SOUP_CONNECTION_IN_USE:
		return "SOUP_CONNECTION_IN_USE";

	case SOUP_CONNECTION_REMOTE_DISCONNECTED:
		return "SOUP_CONNECTION_REMOTE_DISCONNECTED";

	case SOUP_CONNECTION_DISCONNECTED:
		return "SOUP_CONNECTION_DISCONNECTED";

	default:
		return "UNKNOWN_STATE";
	}
}

ProfileConnectionState *
new_profile_connection_state (void)
{
	return g_slice_new0 (ProfileConnectionState);
}

void
free_profile_connection_state (gpointer data)
{
	ProfileConnectionState *conn_state = (ProfileConnectionState *)data;

	if (conn_state)
		g_free (conn_state->using_uri);
}

ProfileEntry *
insert_new_profile_entry (PreconnectionProfile *profile, char *uri, guint hit_count, ProfileEntryType type, ProfileEntryReason reason)
{
	ProfileEntry *profile_entry = new_profile_entry (uri, hit_count);

	if (type == PROFILE_ENTRY_TYPE_CONNECTED) {
		profile->connected_entry =
				g_slist_append (profile->connected_entry, profile_entry);
		(profile->conn_count_current)++;

	} else if (type == PROFILE_ENTRY_TYPE_NON_CONNECTED) {
		switch (reason) {
		case PROFILE_ENTRY_REASON_MAX_CONN:
			profile->non_connected_entry_for_max_conn =
							g_slist_append (profile->non_connected_entry_for_max_conn,
									profile_entry);
			break;
		case PROFILE_ENTRY_REASON_HIT_RATIO:
			profile->non_connected_entry_for_hit_ratio =
					g_slist_append (profile->non_connected_entry_for_hit_ratio,
								profile_entry);
			break;
		case PROFILE_ENTRY_REASON_HOST_IDLE_CONN:
			profile->non_connected_entry_for_host_idle_conn =
					g_slist_append (profile->non_connected_entry_for_host_idle_conn,
							profile_entry);
			break;
		default:
			break;
		}
	}

	return profile_entry;
}

ProfileEntry *
new_profile_entry (char *uri, guint hit_count)
{
	ProfileEntry *entry = g_slice_new0 (ProfileEntry);
	entry->ref_count++;
	entry->uri = g_strdup (uri);
	entry->hit_count = hit_count;

	return entry;
}

void
free_profile_entry (ProfileEntry *entry)
{
	if (entry) {
		g_free (entry->uri);
		if (entry->conn_state_list)
			g_slist_free_full (entry->conn_state_list, free_profile_connection_state);
		unref_profile (entry->profile);
	}
}

ProfileEntry *
ref_profile_entry (ProfileEntry *entry)
{
	if (entry)
		entry->ref_count++;

	return entry;
}

ProfileEntry *
unref_profile_entry (gpointer data)
{
	ProfileEntry *entry = (ProfileEntry *)data;
	if (entry) {
		entry->ref_count--;
		if (entry->ref_count == 0)
			free_profile_entry (entry);
	}
	return entry;
}

PreconnectionProfile *
new_profile1 (char *uri, guint16 hit_count, guint   conn_count_before)
{
	PreconnectionProfile *profile = g_slice_new0 (PreconnectionProfile);
	profile->ref_count++;

	profile->delegate_uri = g_strdup (uri);
	profile->delegate_hit_count = hit_count;
	profile->conn_count_before = conn_count_before;

	return profile;
}

void
free_profile1 (PreconnectionProfile *profile)
{
	if (profile) {
		g_free (profile->delegate_uri);
		g_slist_free_full (profile->connected_entry, (GDestroyNotify)unref_profile_entry);
		g_slist_free_full (profile->non_connected_entry_for_hit_ratio, (GDestroyNotify)free_profile_entry);
		g_slist_free_full (profile->non_connected_entry_for_host_idle_conn, (GDestroyNotify)free_profile_entry);
		g_slist_free_full (profile->non_connected_entry_for_max_conn, (GDestroyNotify)free_profile_entry);
	}
}

PreconnectionProfile *
ref_profile (PreconnectionProfile *profile)
{
	if (profile)
		profile->ref_count++;

	return profile;
}

PreconnectionProfile *
unref_profile (gpointer data)
{
	PreconnectionProfile *profile = (PreconnectionProfile *)data;
	if (profile) {
		profile->ref_count--;
		if (profile->ref_count == 0)
			free_profile1 (profile);
	}
	return profile;
}

void
print_connection_profile1 (GSList *list, FILE *fd_summary, FILE *fd_detail)
{
	PreconnectionProfile *profile;
	ProfileEntry *profile_entry;
	GSList *entry_list;
	ProfileConnectionState *profile_conn_state;
	GSList *conn_state_list;
	struct timeval time_from_requested;

	if (!list)
		return;

	profile = list->data;
	fprintf (fd_summary, "%d,%s,%d,%d,%d,%d,%d,%d",
			profile->delegate_hit_count,
			profile->delegate_uri,
			g_slist_length (profile->connected_entry),
			g_slist_length (profile->non_connected_entry_for_hit_ratio),
			g_slist_length (profile->non_connected_entry_for_host_idle_conn),
			g_slist_length (profile->non_connected_entry_for_max_conn),
			profile->conn_count_before,
			profile->conn_count_after);

	fprintf (fd_detail, "%d\t %s\t %d\t %d\t %d\t %d\t %d\t %d\n",
			profile->delegate_hit_count,
			profile->delegate_uri,
			g_slist_length (profile->connected_entry),
			g_slist_length (profile->non_connected_entry_for_hit_ratio),
			g_slist_length (profile->non_connected_entry_for_host_idle_conn),
			g_slist_length (profile->non_connected_entry_for_max_conn),
			profile->conn_count_before,
			profile->conn_count_after);

	entry_list = profile->connected_entry;
	fprintf (fd_detail, "\t connected_entry \t how_many_used \t hit_count \t connecting time \t origin uri for preconn \n \t\t\t used time \t state \t really connected uri \n");
	while (entry_list) {
		profile_entry = entry_list->data;
		timersub(&(profile_entry->connected_time),
			&(profile_entry->requested_time),
			&(time_from_requested));

		if (!g_str_has_prefix (profile_entry->uri, "http://wap2."))
			fprintf (fd_summary, ",%06ld", time_from_requested.tv_usec);

		fprintf (fd_detail, "\t\t[%d][%d][%ld:%06ld] %s\n", profile_entry->how_many_used, profile_entry->hit_count,
				(time_from_requested).tv_sec,
				(time_from_requested).tv_usec,
				profile_entry->uri);

		conn_state_list = profile_entry->conn_state_list;
		while (conn_state_list) {
			profile_conn_state = conn_state_list->data;
			timersub(&(profile_conn_state->time_stamp),
				&(profile_entry->requested_time),
				&(time_from_requested));
			fprintf (fd_detail, "\t\t      [%ld:%06ld][%s][%s]\n",
					time_from_requested.tv_sec,
					time_from_requested.tv_usec,
					convert_conn_state_to_string(profile_conn_state->state),
					profile_conn_state->using_uri);
			conn_state_list = g_slist_next (conn_state_list);
		}

		if (profile_entry->closed_time.tv_usec) {
			timersub(&(profile_entry->closed_time),
				&(profile_entry->requested_time),
				&(time_from_requested));
			fprintf (fd_detail, "\t\t      [%ld:%06ld][closed]\n",
					time_from_requested.tv_sec,
					time_from_requested.tv_usec);
		}

		fprintf (fd_detail, "\n");

		entry_list = g_slist_next (entry_list);
	}

	entry_list = profile->non_connected_entry_for_hit_ratio;
	fprintf (fd_detail, "\t non_connected_entry_for_hit_ratio\n");
	while (entry_list) {
		profile_entry = entry_list->data;
		fprintf (fd_detail, "\t\t[%d] %s\n", profile_entry->hit_count, profile_entry->uri);
		entry_list = g_slist_next (entry_list);
	}

	entry_list = profile->non_connected_entry_for_host_idle_conn;
	fprintf (fd_detail, "\t non_connected_entry_for_host_idle_conn\n");
	while (entry_list) {
		profile_entry = entry_list->data;
		fprintf (fd_detail, "\t\t[%d] %s\n", profile_entry->hit_count, profile_entry->uri);
		entry_list = g_slist_next (entry_list);
	}

	entry_list = profile->non_connected_entry_for_max_conn;
	fprintf (fd_detail, "\t non_connected_entry_for_max_conn\n");
	while (entry_list) {
		profile_entry = entry_list->data;
		fprintf (fd_detail, "\t\t[%d] %s\n", profile_entry->hit_count, profile_entry->uri);
		entry_list = g_slist_next (entry_list);
	}

	fprintf (fd_summary, "\n");
	fprintf (fd_detail, "\n");
}

void
print_connection_profile (GSList *list)
{
	FILE *fd_summary = NULL;
	FILE *fd_detail = NULL;

	fd_summary = fopen ("/opt/home/root/preconnection-result-summary.txt", "a");
	if (!fd_summary) {
		fprintf (stderr, "[libsoup-profiler] print_connection_profile() fail to open summary\n");
		return;
	}

	fd_detail = fopen ("/opt/home/root/preconnection-result-detail.txt", "a");
	if (!fd_detail) {
		fprintf (stderr, "[libsoup-profiler] print_connection_profile() fail to open detail\n");
		fclose (fd_summary);
		return;
	}

	fprintf (fd_detail, "\n----------------------------------------------------------\n");
	fprintf (fd_detail, "hit\t delegate\t\t connect\t non-hit\t non-idle\t non-max\t before\t after\t \n");

	while (list) {
		print_connection_profile1(list, fd_summary, fd_detail);
		list = g_slist_next (list);
	}

	fclose (fd_summary);
	fclose (fd_detail);
}

GSList *
check_and_print_profile (GSList *profile_list)
{
	GSList *first_print_link = NULL;
	GSList *last_print_link = NULL;
	GSList *remain_link = NULL;
	GSList *current_link = NULL;

	if (!profile_list)
		return profile_list;

	if (!g_slist_length (profile_list))
		return profile_list;

	current_link = first_print_link = profile_list;
	while (current_link) {
		PreconnectionProfile *profile = current_link->data;

		if (0 == profile->conn_count_current) {
			last_print_link = current_link;
		} else {
			profile->delay_count_for_print++;

			if (profile->delay_count_for_print > 10)
				last_print_link = current_link;
			else
				break;
		}

		current_link = g_slist_next (current_link);
	}

	if (last_print_link) {
		remain_link = g_slist_next (last_print_link);
		if (remain_link)
			last_print_link->next = NULL;

		print_connection_profile (first_print_link);
		g_slist_free_full (first_print_link, (GDestroyNotify)unref_profile);

		return remain_link;
	}

	return profile_list;
}

void
soup_profiler_insert_connection_state (ProfileEntry *profile_entry, SoupConnection *conn, ProfileConnectionStateEnum profile_conn_state_enum)
{
	ProfileConnectionState *profile_conn_state;
	SoupConnectionState state;
	char *str_uri_conn = NULL;
	SoupMessageQueueItem *item;
	SoupMessage *msg;
	SoupURI *uri;

	g_return_if_fail (conn != NULL);

	if (!profile_entry)
		return;

	if (profile_conn_state_enum == SOUP_PROFILE_CONN_REQUESTED) {
		gettimeofday (&(profile_entry->requested_time), NULL);
		return;
	}

	if (profile_conn_state_enum == SOUP_PROFILE_CONN_CONNECTED) {
		gettimeofday (&(profile_entry->connected_time), NULL);
		return;
	}

	if (profile_conn_state_enum == SOUP_PROFILE_CONN_CLOSED) {
		gettimeofday (&(profile_entry->closed_time), NULL);
		if (profile_entry->profile)
			(profile_entry->profile->conn_count_current)--;
		unref_profile_entry (profile_entry);
		return;
	}

	state = soup_connection_get_state (conn);

	item = soup_connection_get_current_item (conn);
	if (item) {
		msg = item->msg;
		uri = soup_message_get_uri (msg);
		str_uri_conn = soup_uri_to_string (uri, FALSE);
	}

	if (profile_entry) {
		if ((state == SOUP_CONNECTION_IN_USE) && item)
			(profile_entry->how_many_used)++;

		profile_conn_state = new_profile_connection_state();
		profile_conn_state->state = state;
		gettimeofday (&(profile_conn_state->time_stamp), NULL);
		profile_conn_state->using_uri = str_uri_conn;
		str_uri_conn = NULL;

		profile_entry->conn_state_list = g_slist_append (profile_entry->conn_state_list, profile_conn_state);
	}

	g_free(str_uri_conn);
}
