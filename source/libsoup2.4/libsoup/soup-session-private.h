/* -*- Mode: C; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * Copyright (C) 2000-2003, Ximian, Inc.
 */

#ifndef SOUP_SESSION_PRIVATE_H
#define SOUP_SESSION_PRIVATE_H 1

#include "soup-session.h"
#include "soup-message-private.h"
#include "soup-proxy-uri-resolver.h"

G_BEGIN_DECLS

/* "protected" methods for subclasses */
SoupMessageQueue     *soup_session_get_queue            (SoupSession          *session);

SoupMessageQueueItem *soup_session_make_connect_message (SoupSession          *session,
							 SoupConnection       *conn);
gboolean              soup_session_get_connection       (SoupSession          *session,
							 SoupMessageQueueItem *item,
							 gboolean             *try_pruning);
gboolean              soup_session_cleanup_connections  (SoupSession          *session,
							 gboolean              prune_idle);
void                  soup_session_send_queue_item      (SoupSession          *session,
							 SoupMessageQueueItem *item,
							 SoupMessageCompletionFn completion_cb);
void                  soup_session_unqueue_item         (SoupSession          *session,
							 SoupMessageQueueItem *item);
void                  soup_session_set_item_status      (SoupSession          *session,
							 SoupMessageQueueItem *item,
							 guint                 status_code);

#if ENABLE_TIZEN_PRECONNECTION
guint                 soup_session_get_idle_connection_for_host      (SoupSession  *session,
		                                                 SoupURI      *uri);
SoupConnection       *soup_session_get_connection_with_uri      (SoupSession  *session,
							         SoupURI      *uri);
#endif
/*#if ENABLE(TIZEN_CERTIFICATE_FILE_SET)*/
void                  soup_session_set_certificate_file      (SoupSession          *session,
							 SoupMessageQueueItem *item);
/*#endif*/

//#if ENABLE_TIZEN_SPDY
SoupMessageQueueItem	*add_push_msg_to_queue(SoupSession *session, SoupMessage *msg, SoupConnection	*conn);
SoupMessageQueue	*soup_session_get_push_queue(SoupSession	*session);
void	push_message_completed(SoupMessage *msg, gpointer user_data);
//#endif

G_END_DECLS

#endif /* SOUP_SESSION_PRIVATE_H */
