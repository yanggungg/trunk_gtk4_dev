#ifndef ITX_DRAW_BMP_H_
#define ITX_DRAW_BMP_H_

typedef struct bmp_header
{
	/* Header */
	char signature[2];
	unsigned int   file_size;
	unsigned int   reserved;
	unsigned int   data_offset;

	/* InfoHeader */
	unsigned int   size;
	unsigned int   width;
	unsigned int   height;
	unsigned short planes;
	unsigned short bit_count;
	unsigned int   compression;
	unsigned int   image_size;
	unsigned int   x_pixels_per_m;
	unsigned int   y_pixels_per_m;
	unsigned int   colors_used;
	unsigned int   colors_important;
	/* ColorTable */
} __attribute__ ((packed)) bmp_header_t;

#endif

