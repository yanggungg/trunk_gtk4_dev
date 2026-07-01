#include <gtk/gtk.h>

#define ROOT_WIDTH		1920
#define ROOT_HEIGHT		1080
#define WINDOW_WIDTH	598
#define WINDOW_HEIGHT	302
#define WINDOW_X		((ROOT_WIDTH - WINDOW_WIDTH) / 2)
#define WINDOW_Y		((ROOT_HEIGHT - WINDOW_HEIGHT) / 2)
#define LOOP_X			254
#define LOOP_Y			65
#define LOOP_IMG_NUM	6
#define BACK_IMG_PATH	"/NFDVR/data/gui/bmp/OTM/4D1/waiting.png"
#define LOOP_IMG_PATH	"/NFDVR/data/gui/bmp/OTM/4D1/connecting0%d_02.png"

GdkPixbuf *loopImage[LOOP_IMG_NUM] = {NULL, };
GdkPixbuf *backImage = NULL;

void destroy(void)
{
	int i = 0;
	g_object_unref(backImage);

	for(i=0; i < LOOP_IMG_NUM; i++)
		g_object_unref(loopImage[i]);

	gtk_main_quit ();
}

void load_pixbuf_image(void)
{
	char str_buf[50];
	int i = 0;

	backImage = gdk_pixbuf_new_from_file(BACK_IMG_PATH, NULL);
	
	for(i=0; i < LOOP_IMG_NUM; i++)
	{
		sprintf(str_buf, LOOP_IMG_PATH, i+1);
		loopImage[i] = gdk_pixbuf_new_from_file(str_buf, NULL);
	}
}

gboolean draw_wating_image(gpointer data)
{
	GdkWindow *window;
	static int i = 0;

	if(i >= LOOP_IMG_NUM)
		i = 0;

	window = data;

	if(loopImage[i])
 		gdk_draw_pixbuf(window, NULL, loopImage[i], 0, 0, LOOP_X, LOOP_Y, -1, -1, GDK_RGB_DITHER_NONE, 0, 0);	

	i++;

	return TRUE;
}

int main(void)
{
	GtkWidget *window;
	GdkColor  color;
	GdkPixmap *pixmap;
	GdkGC *gc;
	GtkStyle *style;
	GdkWindow *rootwin; 

	gtk_init(NULL, NULL);

	window = gtk_window_new (GTK_WINDOW_TOPLEVEL);

	gtk_widget_set_size_request(window, WINDOW_WIDTH, WINDOW_HEIGHT);  
	gtk_window_move(GTK_WINDOW(window), WINDOW_X, WINDOW_Y);

	load_pixbuf_image();

	color.red = 0x0;
	color.green = 0x0;
	color.blue = 0x0; 

	rootwin = gdk_get_default_root_window();
	pixmap = gdk_pixmap_new(rootwin, WINDOW_WIDTH, WINDOW_HEIGHT, -1);
	gc = gdk_gc_new(pixmap);
	gdk_gc_set_rgb_fg_color(gc, &color);
	gdk_draw_rectangle(rootwin, gc, TRUE, 0, 0, ROOT_WIDTH, ROOT_HEIGHT);	
	gdk_draw_rectangle(pixmap, gc, TRUE, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
	if(backImage)
		gdk_draw_pixbuf(pixmap, NULL, backImage, 0, 0, 0, 0, -1, -1, GDK_RGB_DITHER_NONE, 0, 0);

	style = gtk_style_new(); 
	style->bg_pixmap[0] = pixmap; 
	gtk_widget_set_style (window, GTK_STYLE(style)); 

	gtk_signal_connect (GTK_OBJECT (window), "destroy", GTK_SIGNAL_FUNC (destroy), NULL);

	gtk_widget_show(window);

	g_timeout_add(1000, draw_wating_image, window->window);

	gtk_main ();

	g_object_unref(pixmap);

	return 0;
}
