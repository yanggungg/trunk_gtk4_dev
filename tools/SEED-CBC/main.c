#include <stdio.h>
#include <time.h>
#include "cryption.h"

#define LINUX			// Otherwise, PC Environment

#if defined(LINUX)
	#include <sys/time.h>
	#include <malloc.h>
#endif

//////////////////////////////
// test
unsigned char kIV1[16] = {
	0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00
};

unsigned char kKEY1[16] = {
	0x00, 0x01, 0x02, 0x03,
	0x04, 0x05, 0x06, 0x07,
	0x08, 0x09, 0x0A, 0x0B,
	0x0C, 0x0D, 0x0E, 0x0F
};

unsigned char plainText1[16] = {
	0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00
};

unsigned char kIV2[16] = {
	0x93, 0xEB, 0x14, 0x9F,
	0x92, 0xC9, 0x90, 0x5B,
	0xAE, 0x5C, 0xD3, 0x4D,
	0xA0, 0x6C, 0x3C, 0x8E
};

unsigned char kKEY2[16] = {
	0xED, 0x24, 0x01, 0xAD,
	0x22, 0xFA, 0x25, 0x59,
	0x91, 0xBA, 0xFD, 0xB0,
	0x1F, 0xEF, 0xD6, 0x97
};

unsigned char plainText2[32] = {
	0xB4, 0x0D, 0x70, 0x03,
	0xD9, 0xB6, 0x90, 0x4B,
	0x35, 0x62, 0x27, 0x50,
	0xC9, 0x1A, 0x24, 0x57,
	0x5B, 0xB9, 0xA6, 0x32,
	0x36, 0x4A, 0xA2, 0x6E,
	0x3A, 0xC0, 0xCF, 0x3A,
	0x9C, 0x9D, 0x0D, 0xCB
};
////////////////////////////////

void fileEncTest()
{
	unsigned char* file_data;
	FILE *fpmp;
	unsigned long file_len;

	unsigned char* cipherText;
	int cipherTextSize;
	int i;
	#if defined(LINUX)
		struct timeval tv;
		unsigned long time_start=0, time_end=0;
	#else
		clock_t clock_start, clock_end;
		double clock_diff;
	#endif

	fpmp = fopen("in.data", "rb");
	fseek(fpmp, 0L, SEEK_END);
	file_len = ftell(fpmp);
	printf("File Length : %d\n\n", file_len);
	file_data = malloc(file_len);
	fclose(fpmp);
	
	fpmp = fopen("in.data", "rb");
	fread(file_data, 1, file_len, fpmp);
	fclose(fpmp);

	setIV(kIV2);
	setKey(kKEY2);

	printf("Encryption Start\n");
	#if defined(LINUX)
		gettimeofday(&tv, NULL);
		time_start=tv.tv_sec;
	#else
		clock_start = clock();
	#endif

	for (i = 0; i < 1000; i++) {
		cipherTextSize = encryption(file_data, file_len, &cipherText);
		if (i != 999) free(cipherText);
	}

	#if defined(LINUX)
		gettimeofday(&tv, NULL);
		time_end=tv.tv_sec;
		printf("ret : %d\n", cipherTextSize);
		printf("Start Time : %ld\n", time_start);
		printf("End   Time : %ld\n", time_end);
		printf("Total Time : %ld\n", time_end - time_start);
	#else
		clock_end = clock();
		clock_diff = difftime(clock_end, clock_start);
		printf("ret : %d\n", cipherTextSize);
		printf("clock diff : %f\n", clock_diff / 1000);
	#endif
	printf("Encryption END\n");

	fpmp = fopen("out.data", "wb");
	fwrite(cipherText, 1, cipherTextSize, fpmp);
	fclose(fpmp);

	free(cipherText);
}

void fileDecTest()
{
	unsigned char* file_data;
	FILE *fpmp;
	unsigned long file_len;

	unsigned char* cipherText;
	int cipherTextSize;
	int i;
	#if defined(LINUX)
		struct timeval tv;
		unsigned long time_start=0, time_end=0;
	#else
		clock_t clock_start, clock_end;
		double clock_diff;
	#endif

	fpmp = fopen("out.data", "rb");
	fseek(fpmp, 0L, SEEK_END);
	file_len = ftell(fpmp);
	printf("File Length : %d\n\n", file_len);
	file_data = malloc(file_len);
	fclose(fpmp);
	
	fpmp = fopen("out.data", "rb");
	fread(file_data, 1, file_len, fpmp);
	fclose(fpmp);

	setIV(kIV2);
	setKey(kKEY2);

	printf("Decryption Start\n");
	#if defined(LINUX)
		gettimeofday(&tv, NULL);
		time_start=tv.tv_sec;
	#else
		clock_start = clock();
	#endif

	for (i = 0; i < 1000; i++) {
		cipherTextSize = decryption(file_data, file_len, &cipherText);
		if (i != 999) free(cipherText);
	}
	
	#if defined(LINUX)
		gettimeofday(&tv, NULL);
		time_end=tv.tv_sec;
		printf("ret : %d\n", cipherTextSize);
		printf("Start Time : %ld\n", time_start);
		printf("End   Time : %ld\n", time_end);
		printf("Total Time : %ld\n", time_end - time_start);
	#else
		clock_end = clock();
		clock_diff = difftime(clock_end, clock_start);
		printf("ret : %d\n", cipherTextSize);
		printf("clock diff : %f\n", clock_diff / 1000);
	#endif
	printf("Decryption END\n");

	fpmp = fopen("out2.data", "wb");
	fwrite(cipherText, 1, cipherTextSize, fpmp);
	fclose(fpmp);

	free(cipherText);
}

int main(void)
{
	fileEncTest();
	printf("\n\n\n");
	fileDecTest();
	/*
	unsigned char* cipherText;
	int cipherTextSize;
	unsigned char* decText;
	int decTextSize;
	int i;

	setIV(kIV2);
	setKey(kKEY2);


	cipherTextSize = encryption(plainText2, sizeof(plainText2), &cipherText);

	printf("Length : %d\n", cipherTextSize);
	for (i = 0; i < cipherTextSize; i++) {
		printf("%02X ", cipherText[i]);
		if ((i + 1) % 4 == 0) printf("\n");
	}
	printf("\n");


	decTextSize = decryption(cipherText, cipherTextSize, &decText);

	printf("Length : %d\n", decTextSize);
	for (i = 0; i < decTextSize; i++) {
		printf("%02X ", decText[i]);
		if ((i + 1) % 4 == 0) printf("\n");
	}
	printf("\n");


	free(decText);
	free(cipherText);
	*/
	#if !defined(LINUX)
		getch();
	#endif

	return 0;
}
