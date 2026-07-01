#ifndef _BMP_H_
#define _BMP_H_
 
#define __u8    unsigned char
#define __u32   unsigned long
#define __u16   unsigned short
 
typedef struct bmp_color_table_entry {
        __u8    blue;
        __u8    green;
        __u8    red;
        __u8    reserved;
} __attribute__ ((packed)) bmp_color_table_entry_t;
 
/* When accessing these fields, remember that they are stored in little
   endian format, so use linux macros, e.g. le32_to_cpu(width)          */
 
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
 
typedef struct bmp_image {
        bmp_header_t header;
        /* We use a zero sized array just as a placeholder for variable
           sized array */
        bmp_color_table_entry_t color_table[0];
} bmp_image_t;
 
/* Data in the bmp_image is aligned to this length */
#define BMP_DATA_ALIGN  4
 
/* Constants for the compression field */
#define BMP_BI_RGB      0
#define BMP_BI_RLE8     1
#define BMP_BI_RLE4     2
 
#endif              /* _BMP_H_ */
 
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
 
 
int main( int argc, char*argv[] )
{
        int i;
        char *fbuff;    
        bmp_image_t *bmp;
 
#if 0   
        for(i=0; i<argc; i++)
                printf("[%d][%s]\n",i, argv[i]);
#endif
 
        if(argc < 3) 
        {              
                printf("bmpload filename.bmp output.r16\n");
                exit(0);
        }
        {       
                struct stat fstat;
                char *filename = argv[1];
                FILE *fp = fopen(filename, "rb");
                if(fp == NULL)
                {
                        printf("%s open failed!!\n", filename);
                        exit(0);                
                }              
 
                stat(filename, &fstat);  
                
                fbuff = calloc ( fstat.st_size, 1);               
                fread(fbuff, 1, fstat.st_size, fp);
                
                fclose(fp); 
                
                printf("[%s] size[%d]\n", filename, fstat.st_size );        
        }       
 
        bmp = (bmp_image_t *)fbuff;
        
        if (!((bmp->header.signature[0]=='B') &&
                (bmp->header.signature[1]=='M'))) 
        {
                printf ("not valid bmp image\n");
                exit(0);
        }
/*
 
24 bit Image Data 
 
The simplest data to read is 24 bit true colour images. In this case the image 
data follows immediately after the information header, that is, there is no 
colour palette. It consists of three bytes per pixel in b,g,r order. Each byte 
gives the saturation for that colour component, 0 for black and 1 for white 
(fully saturated). 
 
Indexed Colour Data 
If the image is indexed colour then immediately after the information header 
there will be a table of infoheader.ncolours colours, each of 4 bytes. The first 
three bytes correspond to b,g,r components, the last byte is reserved/unused but 
could obviously represent the alpha channel. For 8 bit greyscale images this colour 
index will generally just be a greyscale ramp. If you do the sums....then the 
length of the header plus the length of the information block plus 4 times the 
number of palette colours should equal the image data offset. In other words 
14 + 40 + 4 * infoheader.ncolours = header.offset
 
*/
        printf("\n");
        printf("file_size        = [%d]\n", bmp->header.file_size        );
        printf("data_offset      = [%d]\n", bmp->header.data_offset      );
        
        printf("\n");
        printf("size             = [%d]\n", bmp->header.size             );
        printf("width            = [%d]\n", bmp->header.width            );
        printf("height           = [%d]\n", bmp->header.height           );
        printf("planes           = [%d]\n", bmp->header.planes           );
        printf("bit_count        = [%d]\n", bmp->header.bit_count        );
        printf("compression      = [%d]\n", bmp->header.compression      );
        printf("image_size       = [%d]\n", bmp->header.image_size       );
        printf("x_pixels_per_m   = [%d]\n", bmp->header.x_pixels_per_m   );
        printf("y_pixels_per_m   = [%d]\n", bmp->header.y_pixels_per_m   );
        printf("colors_used      = [%d]\n", bmp->header.colors_used      );
        printf("colors_important = [%d]\n", bmp->header.colors_important  );    
/* 
        if(     bmp->header.bit_count != 16 
                        ||  bmp->header.compression != 0 )
        {
                printf ("Sorry, only 16bit, no compress BMP support\n");
                exit(0);
        }
 */
        bmp->header.image_size = bmp->header.width * bmp->header.height 
                                                                        * (bmp->header.bit_count>>3);
        {              
                char *filename = argv[2]; // output
                FILE *fp = fopen(filename, "wb");              
                
                int x=0,y=0;
                unsigned int r,g,b;                    
//                        printf("bbbbbbbbbbbbbbbbbbbbbbbbaaaaaaa\n");        
				if(fp == NULL)
                {
                        printf("%s open failed!!\n", filename);
                        exit(0);                
                }

//				for(y = 0; y < bmp->header.height; y++){
						
	
			
		printf(" bmp->header.height : [%d] ,  bmp->header.width : [%d]\n", bmp->header.height,  bmp->header.width); 
		printf("bmp->header.file_size : [%d]\n", bmp->header.file_size); 
                for(y=0; y < bmp->header.height ; y++)
                {
                        unsigned short *pbuff = &fbuff[bmp->header.file_size ];
                        unsigned short tmp;
                        pbuff -= bmp->header.width * y + 1;

						tmp = 0x0;
						fwrite(&tmp, sizeof(unsigned short),8 ,fp);
                        
						for(x=0; x< bmp->header.width ; x++)
                        {
//								if(x <=0 && x >=6) || )
//									tmp = 0x0;                                                               
                                tmp = *pbuff++;
//								printf("pbuff : [%04x]\n", *pbuff);
                                //tmp = (tmp & 0x001f) | (tmp&~0x001f)<< 1;
                                fwrite(&tmp, sizeof(unsigned short), 1 ,fp);
                        }
						tmp = 0x0;
						fwrite(&tmp, sizeof(unsigned short),8 ,fp);
                }

#if 0               
                for(i=0; i< bmp->header.image_size ; i +=3 )
                {
                        if(++x==bmp->header.width)
                        {       
                                ++y;
                                x=0;
                        }
#if 0         
                        r =     *pbuff++; g= *pbuff++; b= *pbuff++;        
                        printf("[%d][%d]   %02x%02x%02x   %04x\n", y,x,r,g,b, tmp);
#else
/*
    16Bit RAW -> $0A $FF $10 $01  ...
                  |   |   |   |-> Word 1
                   \_/ ----\ /--> Word 0
                    |       |
    Pixel  :        0       1     ...
 
    One Word stores RGB like:       5   6   5  (5:6:5) Direct Color Model!
    -------------------------       |   |   |
                                    B : G : R
                                    hi  >  lo
*/                     
                        r =     (*pbuff++)>>3; g= (*pbuff++)>>2; b= (*pbuff++)>>3;
                        tmp = b<< 11 | g <<5 | r;                     
#endif    
                        fwrite(&tmp, sizeof(tmp), 1 ,fp);
                }
#endif    
                fclose(fp); 
        }
        free(fbuff);
}

