#ifndef __NF_UTIL_IMAGE_HEADER_H__
#define __NF_UTIL_IMAGE_HEADER_H__

#define SWAP_LONG(x) \
			((unsigned int)( \
			(((unsigned int)(x) & (unsigned int)0x000000ffUL) << 24) | \
	 		(((unsigned int)(x) & (unsigned int)0x0000ff00UL) <<  8) | \
			(((unsigned int)(x) & (unsigned int)0x00ff0000UL) >>  8) | \
   			(((unsigned int)(x) & (unsigned int)0xff000000UL) >> 24) ))

#define		fw_ntohl(a)    SWAP_LONG(a)
#define		fw_htonl(a)    SWAP_LONG(a)

#define IH_NMLEN		32			/* Image Name Length */
#define IH_MAGIC	 	0x27051900

typedef struct image_header {
	unsigned int	ih_magic;				/* Image Header Magic Number    */		// 4	
	unsigned int	ih_hcrc;				/* Image Header CRC Checksum    */		// 4 + 4 = 8
	unsigned int	ih_time;				/* Image Creation Timestamp 	*/		// 8 + 4 = 12
	unsigned int	ih_size;				/* Image Data Size				*/		// 12 + 4 = 16
	unsigned int	ih_load;				/* Data  Load  Address			*/		// 16 + 4 = 20
	unsigned int	ih_ep;					/* Entry Point Address			*/		// 20 + 4 = 24
	unsigned int	ih_dcrc;				/* Image Data CRC Checksum		*/		// 24 + 4 = 28
	char			ih_os;					/* Operating System				*/		// 28 + 1 = 29
	char			ih_arch;   				/* CPU architecture				*/		// 29 + 1 = 30
	char			ih_type;   				/* Image Type					*/		// 30 + 1 = 31
	char			ih_comp;    			/* Compression Type				*/		// 31 + 1 = 32
	char			ih_name[IH_NMLEN];  	/* Image Name					*/		// 32 + 32 = 64
} image_header_t;

#define IMAGE_HEADER_SIZE                 sizeof(image_header_t)

#endif

