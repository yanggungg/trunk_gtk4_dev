/*
 * Copyright/Licensing information.
 */

/* inclusion guard */
#ifndef __GOBJ_BUDDY_BUFFER_H__
#define __GOBJ_BUDDY_BUFFER_H__

#include <glib-object.h>

/*
 * Potentially, include other headers on which this header depends.
 */ 
G_BEGIN_DECLS

/*
 * Type declaration.
 */
#define GOBJ_TYPE_BUDDY_BUFFER gobj_buddy_buffer_get_type ()
G_DECLARE_FINAL_TYPE  (GobjBuddyBuffer, gobj_buddy_buffer, GOBJ, BUDDY_BUFFER, GObject)

/*
 * Method definitions.
 */
GobjBuddyBuffer *gobj_buddy_buffer_new (void);
GobjBuddyBuffer *gobj_buddy_buffer_new_malloc (int size);
guint8 *gobj_buddy_buffer_buf_get_addr (GObject *object);
guint gobj_buddy_buffer_buf_get_size (GObject *object);
gint gobj_buddy_buffer_buf_set_addr (GObject *object, guint8 *addr);
guint gobj_buddy_buffer_buf_get_size (GObject *object);
gint gobj_buddy_buffer_buf_set_size (GObject *object, int size);
void gobj_buddy_buffer_set_timestamp(GObject *self, guint64 timestamp);
guint64 gobj_buddy_buffer_get_timestamp(GObject *self);

G_END_DECLS

#endif /*__GOBJ_BUDDY_BUFFER_H__*/
