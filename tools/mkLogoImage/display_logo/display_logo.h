#define __u8    unsigned char
#define __u32   unsigned long
#define __u16   unsigned short

typedef struct bmp_header {
        /* Header */
        char signature[2];
        __u32   file_size;
        __u32   reserved;
        __u32   data_offset;

        /* InfoHeader */
        __u32   size;
        __u32   width;
        __u32   height;
        __u16   planes;
        __u16   bit_count;
        __u32   compression;
        __u32   image_size;
        __u32   x_pixels_per_m;
        __u32   y_pixels_per_m;
        __u32   colors_used;
        __u32   colors_important;
        /* ColorTable */

} __attribute__ ((packed)) bmp_header_t;


#define u64								unsigned long long
#define BMP_FILE_PATH					"/NFDVR/data/gui/bmp/logo.bmp"
#define LOGO_IMAGE_SIZE					675896

#define LOGO_DISPLAY_DRIVER_NAME           "/dev/fb0"

gboolean change_logo(char *buf);

