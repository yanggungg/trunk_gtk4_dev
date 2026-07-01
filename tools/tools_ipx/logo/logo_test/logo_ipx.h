#include <linux/fb.h>

#define VIDEO_OUTPUT_X		1920
#define VIDEO_OUTPUT_Y		1080
#define TI81XX_FB_NAME		"/dev/fb0"
#define TRUE				1
#define FALSE				0

#define FBIOPAN_DISPLAY     0x4606

typedef struct bmp_header {
	/* Header */
	char signature[2];
	__u32 file_size;
	__u32 reserved;
	__u32 data_offset;
	/* InfoHeader */
	__u32 size;
	__u32 width;
	__u32 height;
	__u16 planes;
	__u16 bit_count;
	__u32 compression;
	__u32 image_size;
	__u32 x_pixels_per_m;
	__u32 y_pixels_per_m;
	__u32 colors_used;
	__u32 colors_important;
	/* ColorTable */

} __attribute__ ((packed)) bmp_header_t;



