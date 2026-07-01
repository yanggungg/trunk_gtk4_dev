void setIV(char p_iv[16]);
void setKey(char p_key[16]);
int encryption(unsigned char* input_data, int input_size, unsigned char** output_data);
int decryption(unsigned char* input_data, int input_size, unsigned char** output_data);
