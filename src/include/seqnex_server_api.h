#ifndef __SEQUNEX_SERVER_API_H__
#define __SEQUNEX_SERVER_API_H__

gboolean seqnex_api_send(gint ch, gchar *event_type, gchar *ai_obj, gint64 timestamp, gchar *contents);

#endif /* __SEQUNEX_SERVER_API_H__ */