/*
 * nfanalogclock.c
 *
 * Written by Jungkyu. <parangi22@itxsecurity.com>
 * Copyright (c) ITX security, Feb 26, 2014
 *
 */

#include "../../support/util.h"
#include "../../support/color.h"
#include <math.h>

#include "ix_mem.h"
#include "nfobject.h"
#include "nfanalogclock.h"




////////////////////////////////////////////////////////////
//
// private data types
//





////////////////////////////////////////////////////////////
//
// private variable
//

/* every gdk_draw_arc() call in this file is a full 360-degree circle (ang1=0,
 * ang2=360*64), so there is no direction/angle-offset math to port -- just
 * draw a plain filled circle from the same bbox (x, y, diam, diam). */
static void _fill_circle(cairo_t *cr, gint x, gint y, gint diam)
{
    gdouble radius = diam / 2.0;

    cairo_arc(cr, x + radius, y + radius, radius, 0, 2 * G_PI);
    cairo_fill(cr);
}

static gint _draw_arc_colorbg(NFANALOGCLOCK *nfanaclock, cairo_t *cr)
{
    GdkPoint end_pt;
    GdkColor *color;

    gint bg_col_idx;

    gint subarch;

    gint line_len;
    gint i;

    bg_col_idx = nfui_nfobject_get_bg_color((NFOBJECT*)nfanaclock, NFOBJECT_STATE_NORMAL);
    color = &UX_COLOR(bg_col_idx);
    cairo_set_source_rgb(cr, color->red / 65535.0, color->green / 65535.0, color->blue / 65535.0);
    cairo_rectangle(cr, 0, 0, nfanaclock->diameter, nfanaclock->diameter);
    cairo_fill(cr);

    color = &UX_COLOR(nfanaclock->border_color);
    cairo_set_source_rgb(cr, color->red / 65535.0, color->green / 65535.0, color->blue / 65535.0);
    _fill_circle(cr, 0, 0, nfanaclock->diameter);

    subarch = nfanaclock->diameter-8;

    color = &UX_COLOR(nfanaclock->arcbg_color);
    cairo_set_source_rgb(cr, color->red / 65535.0, color->green / 65535.0, color->blue / 65535.0);
    _fill_circle(cr, 4, 4, subarch);

    color = &UX_COLOR(nfanaclock->font_color);
    cairo_set_source_rgb(cr, color->red / 65535.0, color->green / 65535.0, color->blue / 65535.0);
    /* line width 2 is even -> integer coordinates, no +0.5 pixel-center correction */
    cairo_set_line_width(cr, 2);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
    cairo_set_line_join(cr, CAIRO_LINE_JOIN_MITER);

    line_len = (nfanaclock->diameter-8)/2;

    for (i = 0; i < 12; i++)
    {
        if ((i == 0) || (i == 3) || (i == 6) || (i == 9)) continue;

        end_pt.x = cosf((i*30-90)*M_PI/180) * line_len +  nfanaclock->diameter/2;
        end_pt.y = sinf((i*30-90)*M_PI/180) * line_len + nfanaclock->diameter/2;

        cairo_move_to(cr, nfanaclock->diameter/2, nfanaclock->diameter/2);
        cairo_line_to(cr, end_pt.x, end_pt.y);
        cairo_stroke(cr);
    }

    subarch = nfanaclock->diameter*9/10;

    color = &UX_COLOR(nfanaclock->arcbg_color);
    cairo_set_source_rgb(cr, color->red / 65535.0, color->green / 65535.0, color->blue / 65535.0);
    _fill_circle(cr, (nfanaclock->diameter-subarch)/2, (nfanaclock->diameter-subarch)/2, subarch);

    return 0;
}

static gint _draw_clock_text(NFANALOGCLOCK *nfanaclock, GdkDrawable *drawable)
{
    gint text_w, text_h;
    gint pos_x, pos_y;

// 12
    text_w = nfutil_string_width(0, drawable, nfanaclock->pango_font, "12", NORMAL_SPACING);
    text_h = nfutil_string_height(drawable, nfanaclock->pango_font, "12", NORMAL_SPACING);
    pos_x = (nfanaclock->diameter - text_w)/2;
    pos_y = 4;

    nfutil_draw_short_text(0, NULL, &UX_COLOR(nfanaclock->arcbg_color), drawable, NULL, "12", 0, pos_x, pos_y, text_w, text_h,
        nfanaclock->pango_font, &UX_COLOR(nfanaclock->font_color), NULL, NFALIGN_CENTER, 0, 0, SEMI_CONDENSED_SPACING);

// 3
    text_w = nfutil_string_width(0, drawable, nfanaclock->pango_font, "3", NORMAL_SPACING);
    text_h = nfutil_string_height(drawable, nfanaclock->pango_font, "3", NORMAL_SPACING);
    pos_x = nfanaclock->diameter - text_w - 4;
    pos_y = (nfanaclock->diameter - text_h)/2;

    nfutil_draw_short_text(0, NULL, &UX_COLOR(nfanaclock->arcbg_color), drawable, NULL, "3", 0, pos_x, pos_y, text_w, text_h,
        nfanaclock->pango_font, &UX_COLOR(nfanaclock->font_color), NULL, NFALIGN_RIGHT, 0, 0, SEMI_CONDENSED_SPACING);

// 6
    text_w = nfutil_string_width(0, drawable, nfanaclock->pango_font, "6", NORMAL_SPACING);
    text_h = nfutil_string_height(drawable, nfanaclock->pango_font, "6", NORMAL_SPACING);
    pos_x = (nfanaclock->diameter - text_w)/2;
    pos_y = nfanaclock->diameter - text_h - 4;

    nfutil_draw_short_text(0, NULL, &UX_COLOR(nfanaclock->arcbg_color), drawable, NULL, "6", 0, pos_x, pos_y, text_w, text_h,
        nfanaclock->pango_font, &UX_COLOR(nfanaclock->font_color), NULL, NFALIGN_CENTER, 0, 0, SEMI_CONDENSED_SPACING);

// 9
    text_w = nfutil_string_width(0, drawable, nfanaclock->pango_font, "9", NORMAL_SPACING);
    text_h = nfutil_string_height(drawable, nfanaclock->pango_font, "9", NORMAL_SPACING);
    pos_x = 4;
    pos_y = (nfanaclock->diameter - text_h)/2;

    nfutil_draw_short_text(0, NULL, &UX_COLOR(nfanaclock->arcbg_color), drawable, NULL, "9", 0, pos_x, pos_y, text_w, text_h,
        nfanaclock->pango_font, &UX_COLOR(nfanaclock->font_color), NULL, NFALIGN_LEFT, 0, 0, SEMI_CONDENSED_SPACING);

    return 0;
}

static gint _draw_clock_bg(NFANALOGCLOCK *nfanaclock, GdkDrawable *drawable, cairo_t *cr, gint off_x, gint off_y)
{
    if (nfanaclock->bg_img)
    {

    }
    else
    {
        if (!nfanaclock->bg)
        {
            cairo_t *bg_cr;

            nfanaclock->bg = gdk_pixmap_new(drawable, nfanaclock->diameter, nfanaclock->diameter, -1);

            bg_cr = gdk_cairo_create(nfanaclock->bg);
            _draw_arc_colorbg(nfanaclock, bg_cr);
            _draw_clock_text(nfanaclock, nfanaclock->bg);
            /* nfanaclock->bg is about to be read back as a cairo source below --
             * flush it first (see cw_slider.c for the exact symptom this avoids). */
            cairo_surface_flush(cairo_get_target(bg_cr));
            cairo_destroy(bg_cr);
        }

        off_x += (nfanaclock->object.width - nfanaclock->diameter)/2;
        off_y += (nfanaclock->object.height - nfanaclock->diameter)/2;

        gdk_cairo_set_source_pixmap(cr, nfanaclock->bg, off_x, off_y);
        cairo_paint(cr);
    }

    return 0;
}

static gint _draw_clock_min(NFANALOGCLOCK *nfanaclock, cairo_t *cr, gint off_x, gint off_y)
{
    GdkPoint end_pt;

    gint min, sec;
    gint degree, line_len;

    off_x += nfanaclock->object.width/2;
    off_y += nfanaclock->object.height/2;

    dtf_get_local_hourmin(nfanaclock->timet, 0, &min, &sec);

    /* line width 6 is even -> integer coordinates, no +0.5 pixel-center correction */
    cairo_set_line_width(cr, 6);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
    cairo_set_line_join(cr, CAIRO_LINE_JOIN_MITER);
    {
        GdkColor *color = &UX_COLOR(nfanaclock->min_color);
        cairo_set_source_rgb(cr, color->red / 65535.0, color->green / 65535.0, color->blue / 65535.0);
    }

    degree = min*6 + sec/10;
    line_len = nfanaclock->diameter/2;
    line_len = line_len*8/10;

    end_pt.x = cosf((degree-90)*M_PI/180) * line_len + off_x;
    end_pt.y = sinf((degree-90)*M_PI/180) * line_len + off_y;
    cairo_move_to(cr, off_x, off_y);
    cairo_line_to(cr, end_pt.x, end_pt.y);
    cairo_stroke(cr);

    degree += 180;
    degree = degree > 360 ? (degree-360) : degree;
    line_len /= 8;

    end_pt.x = cosf((degree-90)*M_PI/180) * line_len + off_x;
    end_pt.y = sinf((degree-90)*M_PI/180) * line_len + off_y;
    cairo_move_to(cr, off_x, off_y);
    cairo_line_to(cr, end_pt.x, end_pt.y);
    cairo_stroke(cr);

    return 0;
}

static gint _draw_clock_hour(NFANALOGCLOCK *nfanaclock, cairo_t *cr, gint off_x, gint off_y)
{
    GdkPoint end_pt;

    gint hour, min;
    gint degree, line_len;

    off_x += nfanaclock->object.width/2;
    off_y += nfanaclock->object.height/2;

    dtf_get_local_hourmin(nfanaclock->timet, &hour, &min, 0);

    /* line width 10 is even -> integer coordinates, no +0.5 pixel-center correction */
    cairo_set_line_width(cr, 10);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
    cairo_set_line_join(cr, CAIRO_LINE_JOIN_MITER);
    {
        GdkColor *color = &UX_COLOR(nfanaclock->hour_color);
        cairo_set_source_rgb(cr, color->red / 65535.0, color->green / 65535.0, color->blue / 65535.0);
    }

    degree = hour*30 + min/2;
    line_len = nfanaclock->diameter/2;
    line_len = line_len*5/10;

    end_pt.x = cosf((degree-90)*M_PI/180) * line_len + off_x;
    end_pt.y = sinf((degree-90)*M_PI/180) * line_len + off_y;
    cairo_move_to(cr, off_x, off_y);
    cairo_line_to(cr, end_pt.x, end_pt.y);
    cairo_stroke(cr);

    degree += 180;
    degree = degree > 360 ? (degree-360) : degree;
    line_len /= 8;

    end_pt.x = cosf((degree-90)*M_PI/180) * line_len + off_x;
    end_pt.y = sinf((degree-90)*M_PI/180) * line_len + off_y;
    cairo_move_to(cr, off_x, off_y);
    cairo_line_to(cr, end_pt.x, end_pt.y);
    cairo_stroke(cr);

    return 0;
}

static gint _draw_clock_sec(NFANALOGCLOCK *nfanaclock, cairo_t *cr, gint off_x, gint off_y)
{
    GdkPoint end_pt;
    GdkColor *color;

    gint sec;
    gint degree, line_len;

    off_x += nfanaclock->object.width/2;
    off_y += nfanaclock->object.height/2;

    dtf_get_local_hourmin(nfanaclock->timet, 0, 0, &sec);

    color = &UX_COLOR(nfanaclock->sec_color);
    cairo_set_source_rgb(cr, color->red / 65535.0, color->green / 65535.0, color->blue / 65535.0);
    /* line width 2 is even -> integer coordinates, no +0.5 pixel-center correction */
    cairo_set_line_width(cr, 2);
    cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
    cairo_set_line_join(cr, CAIRO_LINE_JOIN_MITER);

    degree = sec*6;
    line_len = nfanaclock->diameter/2;
    line_len = line_len*8/10;

    end_pt.x = cosf((degree-90)*M_PI/180) * line_len + off_x;
    end_pt.y = sinf((degree-90)*M_PI/180) * line_len + off_y;
    cairo_move_to(cr, off_x, off_y);
    cairo_line_to(cr, end_pt.x, end_pt.y);
    cairo_stroke(cr);

    degree += 180;
    degree = degree > 360 ? (degree-360) : degree;
    line_len /= 8;

    end_pt.x = cosf((degree-90)*M_PI/180) * line_len + off_x;
    end_pt.y = sinf((degree-90)*M_PI/180) * line_len + off_y;
    cairo_move_to(cr, off_x, off_y);
    cairo_line_to(cr, end_pt.x, end_pt.y);
    cairo_stroke(cr);

    off_x -= 5;
    off_y -= 5;
    _fill_circle(cr, off_x, off_y, 10);

    return 0;
}




////////////////////////////////////////////////////////////
//
// private interfaces 
//

static gboolean nfanalogclock_event_handler(NFANALOGCLOCK *nfanaclock, GdkEvent *event, gpointer data)
{
    switch(event->type)
    {
        case GDK_EXPOSE:
        {
            GdkDrawable *drawable;
            cairo_t *cr;
            gint off_x, off_y;

            drawable = nfui_nfobject_get_window((NFOBJECT*)nfanaclock);
            cr = nfui_nfobject_get_cr((NFOBJECT*)nfanaclock);

            nfui_nfobject_get_offset((NFOBJECT*)nfanaclock, &off_x, &off_y);

            _draw_clock_bg(nfanaclock, drawable, cr, off_x, off_y);
            _draw_clock_min(nfanaclock, cr, off_x, off_y);
            _draw_clock_hour(nfanaclock, cr, off_x, off_y);
            _draw_clock_sec(nfanaclock, cr, off_x, off_y);

            nfui_nfobject_release_cr(cr);
        }
        break;

        case GDK_DELETE:
        {
            if (nfanaclock->bg) 
            {
                g_object_unref(nfanaclock->bg);
                nfanaclock->bg = NULL;
            }
        }
        break;

        default :
        break;
    }

    return FALSE;
}




////////////////////////////////////////////////////////////
//
// public interfaces
//


NFANALOGCLOCK* nfui_nfanalogclock_new(gint clock_diameter)
{
    NFANALOGCLOCK *nfanaclock;
    gint i;

    nfanaclock = (NFANALOGCLOCK*)imalloc(sizeof(NFANALOGCLOCK));
    
    if(nfanaclock == NULL)
    {
        g_warning("[NFANALOGCLOCK CREATE ERROR]\n");
        return NULL;
    }

    nfui_nfobject_init((NFOBJECT*)nfanaclock);

    nfanaclock->object.width = 100;
    nfanaclock->object.height = 100;
    nfanaclock->object.type = NFOBJECT_TYPE_NFANALOGCLOCK;
    nfanaclock->object.default_event_handler = nfanalogclock_event_handler;

    nfanaclock->diameter = clock_diameter;

    nfanaclock->font_color = COLOR_IDX(116);
    g_sprintf(nfanaclock->font_name, "Arial bold 19");
    nfanaclock->pango_font = nfanaclock->font_name;

    nfanaclock->border_color = COLOR_IDX(115);
    nfanaclock->arcbg_color = COLOR_IDX(230);
    nfanaclock->sec_color = COLOR_IDX(267);
    nfanaclock->min_color = COLOR_IDX(116);
    nfanaclock->hour_color = COLOR_IDX(116);

    return nfanaclock;
}

gint nfui_nfanalogclock_set_border_color(NFANALOGCLOCK *nfanaclock, guint color_idx)
{
    if (nfanaclock->object.type != NFOBJECT_TYPE_NFANALOGCLOCK) return -1;

    nfanaclock->border_color = color_idx;

    return 0;
}

gint nfui_nfanalogclock_set_archbg_color(NFANALOGCLOCK *nfanaclock, guint color_idx)
{
    if (nfanaclock->object.type != NFOBJECT_TYPE_NFANALOGCLOCK) return -1;

    nfanaclock->arcbg_color = color_idx;

    return 0;
}

gint nfui_nfanalogclock_set_sec_color(NFANALOGCLOCK *nfanaclock, guint color_idx)
{
    if (nfanaclock->object.type != NFOBJECT_TYPE_NFANALOGCLOCK) return -1;

    nfanaclock->sec_color = color_idx;

    return 0;
}

gint nfui_nfanalogclock_set_min_color(NFANALOGCLOCK *nfanaclock, guint color_idx)
{
    if (nfanaclock->object.type != NFOBJECT_TYPE_NFANALOGCLOCK) return -1;

    nfanaclock->min_color = color_idx;

    return 0;
}

gint nfui_nfanalogclock_set_hour_color(NFANALOGCLOCK *nfanaclock, guint color_idx)
{
    if (nfanaclock->object.type != NFOBJECT_TYPE_NFANALOGCLOCK) return -1;

    nfanaclock->hour_color = color_idx;

    return 0;
}

gint nfui_nfanalogclock_set_pango_font(NFANALOGCLOCK *nfanaclock, gchar *pfont, guint fg_idx)
{
    if (nfanaclock->object.type != NFOBJECT_TYPE_NFANALOGCLOCK) return -1;

    if (pfont) 
    {
        if (nffont_is_system_font(pfont))
        {
            nfanaclock->pango_font = pfont;
        }
        else 
        {
            strncpy(nfanaclock->font_name, pfont, sizeof(nfanaclock->font_name));
            nfanaclock->pango_font = nfanaclock->font_name;
        }
    }

    nfanaclock->font_color = fg_idx;

    return 0;
}

gint nfui_nfanalogclock_set_time(NFANALOGCLOCK *nfanaclock, time_t timet)
{
    if (nfanaclock->object.type != NFOBJECT_TYPE_NFANALOGCLOCK) return -1;

    nfanaclock->timet = timet;

    return 0;   
}

gint nfui_nfanalogclock_get_time(NFANALOGCLOCK *nfanaclock, time_t *timet)
{
    if (nfanaclock->object.type != NFOBJECT_TYPE_NFANALOGCLOCK) return -1;

    *timet = nfanaclock->timet;

    return 0;   
}

