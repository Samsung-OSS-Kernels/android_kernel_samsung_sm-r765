/* -*- Mode: C; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * soup-socket-client.c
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

#include <string.h>

#include "soup-socket-client-private.h"
#include "soup-address.h"
#include "TIZEN.h"

//#define TURN_ON_LOG

typedef struct {
	GIOStream *connection;
	GCancellable *cancellable;
	GSocketAddress *address;
	SoupSocketClient *client;
	gint ref_count;

} ProbeAddress;

struct _SoupSocketClientPrivate {
	GSocketFamily family;
	GSocketType type;
	GSocketProtocol protocol;
	GSocketAddress *local_address;
	guint timeout;
	GHashTable *app_proxies;
	gboolean tls;
	GTlsCertificateFlags tls_validation_flags;

	GSimpleAsyncResult *result;
	GCancellable *cancellable;
	GCancellable *cancellable_probe;
	GSocketConnectable *connectable;

	GProxyAddress *proxy_addr;
	GSocketAddress *current_addr;
	GSocket *current_socket;
	GIOStream *connection;
	GError *last_error;
	gboolean notified_client_to_complete;

	GList *probes;
	gulong cancellable_handler_id;
};

G_DEFINE_TYPE (SoupSocketClient, soup_socket_client, G_TYPE_OBJECT);

enum
{
	EVENT,
	LAST_SIGNAL
};

static guint signals[LAST_SIGNAL] = { 0 };

enum
{
	PROP_NONE,
	PROP_TIMEOUT,
};

#define SOUP_SOCKET_CLIENT_GET_PRIVATE(o) (G_TYPE_INSTANCE_GET_PRIVATE ((o), SOUP_TYPE_SOCKET_CLIENT, SoupSocketClientPrivate))

static gchar *
get_printable_address (GSocketAddress *address)
{
	GInetSocketAddress *gisa = (GInetSocketAddress*)address;
	GInetAddress *gia = NULL;

	if (!address)
		return NULL;

	gia = g_inet_socket_address_get_address (gisa);
	if (!gia)
		return NULL;

	return g_inet_address_to_string(gia);
}

static gchar *
get_printable_address_from_connection (GSocketConnection *connection)
{
	GSocketAddress *address = NULL;
	gchar *result = NULL;

	if (!connection)
		return NULL;

	address = g_socket_connection_get_remote_address (G_SOCKET_CONNECTION (connection), NULL);
	result = get_printable_address (address);
	g_object_unref (address);

	return result;
}

static ProbeAddress *
probe_new (SoupSocketClient *client, GSocket *socket, GSocketAddress *address, GCancellable *cancellable)
{
	ProbeAddress *probe = g_slice_new0 (ProbeAddress);

	probe->ref_count++;
	probe->client = g_object_ref (client);
	probe->connection = (GIOStream *) g_socket_connection_factory_create_connection (socket);
	probe->address = g_object_ref (address);

	if (cancellable)
		probe->cancellable = g_object_ref (cancellable);
	else
		probe->cancellable = NULL;

	return probe;
}

static ProbeAddress *
probe_ref (ProbeAddress *probe)
{
	if (probe)
		probe->ref_count++;

	return probe;
}

static void
probe_unref (ProbeAddress *probe)
{
	if (!probe)
		return;

	probe->ref_count--;
	if (probe->ref_count)
		return;

	if (!g_cancellable_is_cancelled (probe->cancellable)) {
#ifdef TURN_ON_LOG
		TIZEN_SECURE_LOGD("probe[%p][%s] canceled before unref cancellable", probe, get_printable_address_from_connection ((GSocketConnection *)probe->connection));
#endif
		g_cancellable_cancel (probe->cancellable);
	}

	g_object_unref (probe->cancellable);
	probe->cancellable = NULL;

	g_object_unref (probe->connection);
	probe->connection = NULL;

	g_object_unref (probe->address);
	probe->address = NULL;

	g_object_unref (probe->client);
	probe->client = NULL;

#ifdef TURN_ON_LOG
	TIZEN_LOGD("probe[%p] deleted", probe);
#endif
}

static void
add_probe_to_list (SoupSocketClient *client, ProbeAddress *probe)
{
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);

	if (!priv || !probe)
		return;

	priv->probes = g_list_append(priv->probes, probe_ref (probe));
}

static void
remove_probe_from_list (SoupSocketClient *client, ProbeAddress *probe)
{
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);
	GList *list;

	if (!priv || !probe)
		return;

	list = g_list_find (priv->probes, probe);
	if (list) {
		probe_unref (list->data);
		priv->probes = g_list_delete_link (priv->probes, list);

#ifdef TURN_ON_LOG
		TIZEN_LOGD("[%p] probe[%p] removed", client, list->data);
#endif
	}
}

static gboolean
is_empty_probe_list (SoupSocketClient *client)
{
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);

	if (!priv || !priv->probes)
		return TRUE;

	return FALSE;
}

static void
soup_socket_client_init (SoupSocketClient *client)
{
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);

	priv->type = G_SOCKET_TYPE_STREAM;
	priv->cancellable_handler_id = 0;
}


static void
soup_socket_client_set_property (GObject *object, guint prop_id,
				const GValue *value, GParamSpec *pspec)
{
	switch (prop_id) {
	case PROP_TIMEOUT:
		soup_socket_client_set_timeout (SOUP_SOCKET_CLIENT (object), g_value_get_uint (value));
		break;
	default:
		G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
		break;
	}
}

static void
soup_socket_client_get_property (GObject *object, guint prop_id,
			 GValue *value, GParamSpec *pspec)
{
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (object);

	switch (prop_id) {
	case PROP_TIMEOUT:
		g_value_set_uint (value, priv->timeout);
		break;
	default:
		G_OBJECT_WARN_INVALID_PROPERTY_ID (object, prop_id, pspec);
		break;
	}
}

void
soup_socket_client_set_timeout (SoupSocketClient *client,
			     guint          timeout)
{
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);

	if (priv->timeout == timeout)
	return;

	priv->timeout = timeout;
	g_object_notify (G_OBJECT (client), "timeout");
}


guint
soup_socket_client_get_timeout (SoupSocketClient *client)
{
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);
	return priv->timeout;
}

static void
soup_socket_client_finalize (GObject *object)
{
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (object);
#ifdef TURN_ON_LOG
	TIZEN_LOGD("<%p>finalize", object);
#endif

	g_object_unref (priv->connectable);

	if (priv->cancellable && priv->cancellable_handler_id)
		g_cancellable_disconnect (priv->cancellable, priv->cancellable_handler_id);
	if (priv->cancellable)
		g_object_unref (priv->cancellable);

	if (priv->cancellable_probe)
		g_object_unref (priv->cancellable_probe);

	if (priv->current_addr)
		g_object_unref (priv->current_addr);

	if (priv->current_socket)
		g_object_unref (priv->current_socket);

	if (priv->proxy_addr)
		g_object_unref (priv->proxy_addr);

	G_OBJECT_CLASS (soup_socket_client_parent_class)->finalize (object);
}

static void
soup_socket_client_class_init (SoupSocketClientClass *socket_client_class)
{
	GObjectClass *gobject_class = (GObjectClass *)socket_client_class;

	g_type_class_add_private (socket_client_class, sizeof (SoupSocketClientPrivate));

	gobject_class->finalize = soup_socket_client_finalize;
	gobject_class->set_property = soup_socket_client_set_property;
	gobject_class->get_property = soup_socket_client_get_property;

	/* signals */
	signals[EVENT] =
		g_signal_new ("event",
			      G_OBJECT_CLASS_TYPE (gobject_class),
			      G_SIGNAL_RUN_LAST,
			      0,
			      NULL, NULL,
			      NULL,
			      G_TYPE_NONE, 3,
			      G_TYPE_SOCKET_CLIENT_EVENT,
			      G_TYPE_SOCKET_CONNECTABLE,
			      G_TYPE_IO_STREAM);

	/* properties */
	g_object_class_install_property (
		gobject_class, PROP_TIMEOUT,
		g_param_spec_uint (SOUP_SOCKET_CLIENT_TIMEOUT,
				   "Timeout value",
				   "Value in seconds to timeout a blocking I/O",
				   0, G_MAXUINT, 0,
				   G_PARAM_READWRITE));
}

SoupSocketClient *
soup_socket_client_new (void)
{
#ifdef TURN_ON_LOG
	SoupSocketClient *object = g_object_new (SOUP_TYPE_SOCKET_CLIENT, NULL);
	TIZEN_LOGD("<%p>start", object);
	return object;
#else
	return g_object_new (SOUP_TYPE_SOCKET_CLIENT, NULL);
#endif
}

static void
clarify_connect_error (GError             *error,
		       GSocketConnectable *connectable,
		       GSocketAddress     *address)
{
	const char *name;
	char *tmp_name = NULL;

	if (G_IS_PROXY_ADDRESS (address)) {
		name = tmp_name = g_inet_address_to_string (g_inet_socket_address_get_address (G_INET_SOCKET_ADDRESS (address)));
		g_prefix_error (&error, "Could not connect to proxy server %s: ", name);
	} else {
		if (G_IS_NETWORK_ADDRESS (connectable))
			name = g_network_address_get_hostname (G_NETWORK_ADDRESS (connectable));
		else if (G_IS_NETWORK_SERVICE (connectable))
			name = g_network_service_get_domain (G_NETWORK_SERVICE (connectable));
		else if (G_IS_INET_SOCKET_ADDRESS (connectable))
			name = tmp_name = g_inet_address_to_string (g_inet_socket_address_get_address (G_INET_SOCKET_ADDRESS (connectable)));
		else
			name = NULL;

		if (name)
			g_prefix_error (&error, "Could not connect to %s: ", name);
		else
			g_prefix_error (&error, "Could not connect: ");
	}

	g_free (tmp_name);
}

static GSocket *
create_socket (SoupSocketClient  *client,
	       GSocketAddress *dest_address,
	       GError        **error)
{
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);
	GSocketFamily family;
	GSocket *socket;

	family = g_socket_address_get_family (dest_address);

	socket = g_socket_new (family, priv->type, priv->protocol, error);
	if (!socket) {
		if (error && *error)
			TIZEN_LOGE ("client[%p] error code[%d] msg[%s] fail to g_socket_new", client, (*error)->code, (*error)->message);
		return NULL;
	}

	if (priv->timeout)
		g_socket_set_timeout (socket, priv->timeout);

	return socket;
}

static void
soup_socket_client_emit_event (SoupSocketClient       *client,
			    GSocketClientEvent  event,
			    GSocketConnectable  *connectable,
			    GIOStream           *connection)
{
#ifdef TURN_ON_LOG
	TIZEN_LOGD("[%p]event [%d]", client, event);
#endif
	g_signal_emit (client, signals[EVENT], 0, event, connectable, connection);
}

static void
soup_socket_client_enumerator_callback (GObject      *object,
				     GAsyncResult *result,
				     gpointer      user_data);

static void
soup_socket_client_async_connect_complete (SoupSocketClient *client)
{
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);

	if (!priv)
		return;

	if (priv->notified_client_to_complete)
		return;

	priv->notified_client_to_complete = TRUE;

#ifdef TURN_ON_LOG
	TIZEN_LOGD("[%p] priv[%p] start", client, priv);
#endif
	soup_socket_client_emit_event (client, G_SOCKET_CLIENT_COMPLETE, priv->connectable, priv->connection);

	if (priv->last_error) {
		TIZEN_SECURE_LOGD ("[%p][%s]", client, priv->last_error->message);
		g_simple_async_result_take_error (priv->result, priv->last_error);
		priv->last_error = NULL;
	} else {
		g_assert (priv->connection);

		if (!G_IS_SOCKET_CONNECTION (priv->connection)) {
			GSocketConnection *wrapper_connection;

			wrapper_connection = g_tcp_wrapper_connection_new (priv->connection,
									 priv->current_socket);
			g_object_unref (priv->connection);
			priv->connection = (GIOStream *)wrapper_connection;
		}

      g_simple_async_result_set_op_res_gpointer (priv->result,
						 priv->connection,
						 g_object_unref);
    }

	g_object_ref (client);

	g_simple_async_result_complete (priv->result);
	g_object_unref (priv->result);
	priv->result = NULL;

	g_object_unref (client);
}

static void
soup_socket_client_tls_handshake_callback (GObject      *object,
					GAsyncResult *result,
					gpointer      user_data)
{
	SoupSocketClient *client = user_data;
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);

	if (g_tls_connection_handshake_finish (G_TLS_CONNECTION (object), result, &priv->last_error)) {
		g_object_unref (priv->connection);
		priv->connection = G_IO_STREAM (object);

		soup_socket_client_emit_event (client, G_SOCKET_CLIENT_TLS_HANDSHAKED, priv->connectable, priv->connection);
		soup_socket_client_async_connect_complete (client);
	} else {
      g_object_unref (object);
      soup_socket_client_async_connect_complete (client);
      // FIXME set error and complete?
    }
}

static void
soup_socket_client_tls_handshake (SoupSocketClient *client)
{
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);
	GIOStream *tlsconn;

#ifdef TURN_ON_LOG
	TIZEN_LOGD("[%p]start", client);
#endif

	if (!priv->tls) {
#ifdef TURN_ON_LOG
	TIZEN_LOGD("[%p] no tls", client);
#endif
		soup_socket_client_async_connect_complete (client);
		return;
	}

	tlsconn = g_tls_client_connection_new (priv->connection, priv->connectable, &priv->last_error);
	if (tlsconn) {
		g_tls_client_connection_set_validation_flags (G_TLS_CLIENT_CONNECTION (tlsconn),
								priv->tls_validation_flags);
		soup_socket_client_emit_event (client, G_SOCKET_CLIENT_TLS_HANDSHAKING, priv->connectable, G_IO_STREAM (tlsconn));
#ifdef TURN_ON_LOG
		TIZEN_LOGD("[%p] handshake tls", client);
#endif
		g_tls_connection_handshake_async (G_TLS_CONNECTION (tlsconn),
				G_PRIORITY_DEFAULT,
				priv->cancellable,
				soup_socket_client_tls_handshake_callback,
				client);
	} else {
#ifdef TURN_ON_LOG
		TIZEN_LOGD("[%p] fail to handshake tls", client);
#endif
		soup_socket_client_async_connect_complete (client);
		// FIXME set error and complete?
	}
}

static void
soup_socket_client_probe_connected_callback (GObject      *source,
				    GAsyncResult *result,
				    gpointer      user_data)
{
	GSocketConnection *connection = G_SOCKET_CONNECTION (source);
	ProbeAddress *probe = (ProbeAddress *)user_data;
	SoupSocketClient *client = probe->client;
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);
	GSocketAddress *address;
	GError *error = NULL;

	if (!priv) {
		TIZEN_LOGE("client[%p] priv[%p] probe[%p] priv is NULL, so unref probe", client, priv, probe);
		probe_unref (probe);
		return;
	}

	if (probe->cancellable && g_cancellable_is_cancelled (probe->cancellable)) {
#ifdef TURN_ON_LOG
			TIZEN_LOGD("client[%p] probe[%p] already canceled", client, probe);
#endif
		if (!(priv->last_error)) {
			g_cancellable_set_error_if_cancelled (probe->cancellable, &priv->last_error);
#ifdef TURN_ON_LOG
			TIZEN_LOGD ("client[%p] priv[%p] probe[%p] set error code[%d][%s]", client, priv, probe, priv->last_error->code, priv->last_error->message);
#endif
		}

		soup_socket_client_async_connect_complete (client);

		remove_probe_from_list (client, probe);
		probe_unref (probe);
		return;
	}

	if (!g_socket_connection_connect_finish (connection, result, &error)) {
		// FIXME : check other addresses
		clarify_connect_error (error, priv->connectable,
			  priv->current_addr);
		g_clear_error (&priv->last_error);
		priv->last_error = error;

		TIZEN_SECURE_LOGE("[%p] error[%s]", client, priv->last_error->message);

		remove_probe_from_list (client, probe);
		probe_unref (probe);

		if (!priv->probes && !priv->connection) {
			TIZEN_LOGD ("no connection can connected");
			soup_socket_client_async_connect_complete (client);
		}

		return;
	}

	address = g_socket_connection_get_remote_address (connection,  &error);
	if (!address) {
		TIZEN_LOGE ("[%p] no address error[%s]", client, error->message);

		g_clear_error (&priv->last_error);
		priv->last_error = error;

		remove_probe_from_list (client, probe);
		probe_unref (probe);

		if (!priv->probes && !priv->connection) {
			TIZEN_LOGD ("no connection can connected");
			soup_socket_client_async_connect_complete (client);
		}

		return;
	}

	if (priv->cancellable_handler_id) {
		g_cancellable_disconnect (priv->cancellable, priv->cancellable_handler_id);
		priv->cancellable_handler_id = 0;
	}
	g_list_free_full (priv->probes, probe_unref);
	priv->probes = NULL;

	if (!priv->connection) {
		priv->current_socket = g_object_ref (g_socket_connection_get_socket (connection));
		priv->current_addr = address;
		priv->connection = g_object_ref (connection);
//		soup_socket_client_connected_callback (source, result, client);
		// FIXME ref client???

#ifdef TURN_ON_LOG
		TIZEN_SECURE_LOGD("client[%p] probe[%p] [%s] CONNECTED", client, probe, get_printable_address (priv->current_addr));
#endif
		if (priv->last_error)
			g_clear_error (&priv->last_error);
		soup_socket_client_emit_event (client, G_SOCKET_CLIENT_CONNECTED, priv->connectable, priv->connection);

  /* wrong, but backward compatible */
//  g_socket_set_blocking (priv->current_socket, TRUE); // FIXME ?????

		soup_socket_client_tls_handshake (client);
	}

	probe_unref (probe);
}

static void
connect_probe (SoupSocketClient *client, GSocketAddress *address)
{
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);
	ProbeAddress *probe;
	GSocket *socket;

	g_return_if_fail (SOUP_IS_SOCKET_CLIENT (client));
	g_return_if_fail (priv != NULL);
	g_return_if_fail (address != NULL);

	socket = create_socket (client, address, &priv->last_error);
	if (!socket) {
		TIZEN_SECURE_LOGD ("client[%p] [%s] fail to create socket", client, get_printable_address (address));
		return;
	}

	probe = probe_new (client, socket, address, priv->cancellable_probe);
	add_probe_to_list (client, probe);

	g_object_unref (socket);

#ifdef TURN_ON_LOG
	TIZEN_SECURE_LOGD("client[%p] [%s] connecting", client, get_printable_address (probe->address));
#endif

	g_socket_connection_connect_async (G_SOCKET_CONNECTION (probe->connection),
						probe->address, probe->cancellable,
						soup_socket_client_probe_connected_callback, probe_ref (probe));

	probe_unref (probe);
}

static void
cancel_handler (GCancellable *cancellable,
			    gpointer       user_data)
{
	SoupSocketClient *client = SOUP_SOCKET_CLIENT (user_data);
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);

	g_return_if_fail (priv != NULL);
	g_clear_error (&priv->last_error);
	g_cancellable_set_error_if_cancelled (priv->cancellable, &priv->last_error);
	g_cancellable_cancel (priv->cancellable_probe);
	soup_socket_client_async_connect_complete (client);
}

static void
soup_socket_client_enumerator_callback (GObject      *object,
				     GAsyncResult *result,
				     gpointer      user_data)
{
	GSocketAddressEnumerator *enumerator = G_SOCKET_ADDRESS_ENUMERATOR (object);
	SoupSocketClient *client = SOUP_SOCKET_CLIENT (user_data);
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);
	GSocketAddress *address = NULL;
	GError *tmp_error = NULL;

#ifdef TURN_ON_LOG
	TIZEN_LOGD("[%p]start", client);
#endif

	g_return_if_fail (SOUP_IS_SOCKET_CLIENT (client));
	g_return_if_fail (priv != NULL);

	if (priv->cancellable &&
			g_cancellable_set_error_if_cancelled (priv->cancellable, &priv->last_error)) {
#ifdef TURN_ON_LOG
		TIZEN_LOGD("[%p] canceled", client);
#endif
		soup_socket_client_async_connect_complete (client);
		g_object_unref (client);
		return;
	}

	address = g_socket_address_enumerator_next_finish (enumerator,
							     result, &tmp_error);
	if (!address) {
		if (tmp_error) {
			g_clear_error (&priv->last_error);
			priv->last_error = tmp_error;
		} else if (priv->last_error == NULL)
			g_set_error_literal (&priv->last_error, G_IO_ERROR, G_IO_ERROR_FAILED,
	                             "Unknown error on connect");

#ifdef TURN_ON_LOG
			TIZEN_LOGD("[%p] no address", client);
#endif
		soup_socket_client_async_connect_complete (client);
		g_object_unref (client);
		return;
	}

	// FIXME no connection here!
	soup_socket_client_emit_event (client, G_SOCKET_CLIENT_CONNECTING, priv->connectable, NULL/*priv->connection*/);

	if (priv->cancellable) {
		priv->cancellable_probe = g_cancellable_new ();
		priv->cancellable_handler_id = g_cancellable_connect (priv->cancellable, G_CALLBACK (cancel_handler), client, NULL);
	}

	while (address) {
		// FIXME ipv6-test.com
		if (g_socket_address_get_family (address) != G_SOCKET_FAMILY_IPV4) {
			g_object_unref (address);
			address = g_socket_address_enumerator_next(enumerator, NULL, NULL);
			continue;
		}

		connect_probe (client, address);
		g_object_unref (address);

		address = g_socket_address_enumerator_next(enumerator, NULL, NULL);
	}

	if (is_empty_probe_list (client)) {
		TIZEN_LOGD ("client[%p] No available probe", client);
		g_clear_error (&priv->last_error);
		g_set_error_literal (&priv->last_error, G_IO_ERROR, G_IO_ERROR_FAILED,
                             "Unknown error on connect");
		soup_socket_client_async_connect_complete (client);
	} else {
		soup_socket_client_emit_event (client, G_SOCKET_CLIENT_RESOLVED, priv->connectable, NULL);
	}

	g_object_unref (client);
}

void
soup_socket_client_connect_async (SoupSocketClient       *client,
			       GSocketConnectable  *connectable,
			       GCancellable        *cancellable,
			       GAsyncReadyCallback  callback,
			       gpointer             user_data)
{
	SoupSocketClientPrivate *priv = SOUP_SOCKET_CLIENT_GET_PRIVATE (client);
	GSocketAddressEnumerator *enumerator;

#ifdef TURN_ON_LOG
	TIZEN_LOGD("[%p]start", client);
#endif

	g_return_if_fail (SOUP_IS_SOCKET_CLIENT (client));
	g_return_if_fail (priv != NULL);

	priv->result = g_simple_async_result_new (G_OBJECT (client),
						callback, user_data,
						soup_socket_client_connect_async);

	priv->cancellable = cancellable ? g_object_ref (cancellable) : NULL;

	priv->last_error = NULL;
	priv->connectable = g_object_ref (connectable);

	enumerator = g_socket_connectable_enumerate (connectable);

	soup_socket_client_emit_event (client, G_SOCKET_CLIENT_RESOLVING, priv->connectable, NULL);
	g_socket_address_enumerator_next_async (enumerator,
					  priv->cancellable,
					  soup_socket_client_enumerator_callback,
					  g_object_ref (client));
	g_object_unref (enumerator);
}

GSocketConnection *
soup_socket_client_connect_finish (SoupSocketClient  *client,
				GAsyncResult   *result,
				GError        **error)
{
  GSimpleAsyncResult *simple = G_SIMPLE_ASYNC_RESULT (result);

#ifdef TURN_ON_LOG
	TIZEN_LOGD("[%p]start", client);
#endif

  if (g_simple_async_result_propagate_error (simple, error))
    return NULL;

  return g_object_ref (g_simple_async_result_get_op_res_gpointer (simple));
}
