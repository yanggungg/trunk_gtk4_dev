#include <stdio.h>
#include <stdlib.h>
#include "seedcbc.h"
#include "cryption.h"

unsigned char gIV[16] = {
	0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00
};

unsigned char gKEY[16] = {
	0x00, 0x01, 0x02, 0x03,
	0x04, 0x05, 0x06, 0x07,
	0x08, 0x09, 0x0A, 0x0B,
	0x0C, 0x0D, 0x0E, 0x0F
};


void setIV(char p_iv[16])
{
	memcpy(gIV, p_iv, 16);
}

void setKey(char p_key[16])
{
	memcpy(gKEY, p_key, 16);
}

int encryption(unsigned char* input_data, int input_size, unsigned char** output_data)
{
	unsigned char* ciphertext = malloc(input_size + 1 + 16);
	int outlen1, outlen2;
	int ret;
	KISA_SEED_CBC_INFO seed;

	ret = KISA_SEED_CBC_init(&seed, SEED_ENCRYPT, gKEY, gIV);
	if (ret != 1) {
		free(ciphertext);
		return -1;
	}

	ret = KISA_SEED_CBC_process(&seed, input_data, input_size, ciphertext, &outlen1);
	if (ret != 1) {
		free(ciphertext);
		return -1;
	}

	ret = KISA_SEED_CBC_close(&seed, ciphertext + outlen1, &outlen2);
	if (ret != 1) {
		free(ciphertext);
		return -1;
	}  
 
	*output_data = ciphertext;
	return outlen1 + outlen2;
}

int decryption(unsigned char* input_data, int input_size, unsigned char** output_data)
{
	unsigned char* plaintext = malloc(input_size + 1 + 16);
	int outlen1, outlen2;
	int ret;
	KISA_SEED_CBC_INFO seed;
 
	ret = KISA_SEED_CBC_init(&seed, SEED_DECRYPT, gKEY, gIV);
	if (ret != 1) {
		free(plaintext);
		return -1;
	}

	ret = KISA_SEED_CBC_process(&seed, input_data, input_size, plaintext, &outlen1);
	if (ret != 1) {
		free(plaintext);
		return -1;
	}

	ret = KISA_SEED_CBC_close(&seed, plaintext + outlen1, &outlen2);
	if (ret != 1) {
	  free(plaintext);
	  return -1;
	}

	*output_data = plaintext;
	return outlen1 + outlen2;
}
