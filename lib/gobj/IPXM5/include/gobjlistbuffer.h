/*
 * Copyright/Licensing information.
 */

/* inclusion guard */
#ifndef __GOBJ_LIST_BUFFER_H__
#define __GOBJ_LIST_BUFFER_H__

#include <glib-object.h>

/*
 * Potentially, include other headers on which this header depends.
 */ 
G_BEGIN_DECLS

/*
 * Type declaration.
 */
#define GOBJ_TYPE_LIST_BUFFER (gobj_list_buffer_get_type ())
G_DECLARE_FINAL_TYPE (GobjListBuffer, gobj_list_buffer, GOBJ, LIST_BUFFER, GObject)

struct _GobjListBuffer {
      GObject      parent_instance;
	
	/* Other members, including private data. */
    /* pointer to data and its size */
	GList *buffer_list;	
};

/*
 * Method definitions.
 */
GobjListBuffer *gobj_list_buffer_new (void);
void gobj_list_buffer_push (GobjListBuffer *list_buffer, GObject *child_buffer);

G_END_DECLS

#endif /*__GOBJ_LIST_BUFFER_H__*/
