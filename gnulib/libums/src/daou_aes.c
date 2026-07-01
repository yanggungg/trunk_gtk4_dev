#include <stdio.h>
#include <string.h>
#include <aes.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <daou_aes.h>

#define         SUCC            0
#define         FAIL            -1
#define         BUFFERZISE	4096

/**
   * 자체 config의 password를 암호화 할 키
   * KEY = ewin
   * IV  = bizclient&server
   */
unsigned char daoukey[4+1] = {
	0x65, 0x77, 0x69, 0x6E
};

unsigned char daoukey2[8+1] = {
	0x66, 0x69, 0x67, 0x68, 0x74, 0x69, 0x6e, 0x67, 0x00 
};

unsigned char iv[] = {
	0x62, 0x69, 0x7A, 0x63, 0x6C, 0x69, 0x65, 0x6E,
	0x74, 0x26, 0x73, 0x65, 0x72, 0x76, 0x65, 0x72
};

unsigned char encrypt_key[] = {0x24 ,0x31,0x31,0x62,0x69,0x7A,0x73,0x65,0x72,0x76,0x65,0x72,0x31,0x33,0x26,0x3F,0x00};
unsigned char encrypt_iv[] = {0x26,0x38,0x33,0x63,0x6C,0x69,0x65,0x6E,0x74,0x62,0x69,0x7A,0x31,0x33,0x24,0x21,0x00};

void _biz_str2hexn(unsigned char s[], char *dest, int n) 
{ 
	int i;
	for(i = 0;n-->0;s++, i += 2){ 
		if( *s == NULL && n > 0 ) {
			sprintf(dest + i, "00" ); 
		}
		else{
			sprintf(dest + i, "%0.2x", (unsigned char)*s); 
		}
	} 
}

void _biz_hex2str(char *h, char *s) {
        int i;
        while(sscanf(h, "%02x", &i) == 1 ) {
                *s++ = i;
                h += 2;
        }
        *s = 0;
}

/*man
 *--------------------------------------------------------------------
 *함수이름: st_cutLastPadding()
 *개요    :  뒤 패딩 제거
 *
 *인수    : char        *sStr        -> 입출력용 : source string
 *리턴값  : 없음
 *부수효과:
 *문제점  :
 *---------------------------------------------------------------------
 */
/* 뒤 패딩 제거 */
void st_cutLastPadding( char *sStr)
{

    	int  iIdx=0, iPaddingSize;
    	int  iLen;
	char cPaddingChr;

	iLen = strlen( sStr );
	cPaddingChr = sStr[iLen-1];

    	if( cPaddingChr <= 0x00 || cPaddingChr > 0x10 )
        	return ;

	iPaddingSize=(int)cPaddingChr;

	if( iLen )  {
        	for( iIdx=iLen ; iIdx>0 ; iIdx-- ) {
                	if(iPaddingSize-- == 0 || sStr[iIdx-1] != cPaddingChr )
                		break;
        	}
        	sStr[iIdx] = NULL;
    	}
}

/*man
 *--------------------------------------------------------------------
 *함수이름: st_AddPadding()
 *개요    : 뒤 패딩  붙이기
 *
 *인수    : char        *str        -> 입출력용 : source string
 *          int         iPaddingLen -> 길이, Padding이 될 문자
 *리턴값  : 없음 
 *부수효과:
 *문제점  :
 *---------------------------------------------------------------------
 */
/* 뒤 패딩  붙이기 */
void st_AddPadding( char* sStr, int iPaddingLen )
{

        int iLen, iIdx;

	iLen = strlen(sStr);

        if( iPaddingLen <= 0)
                return;
	for( iIdx=0; iIdx<iPaddingLen; iIdx++)    {
		sStr[iLen+iIdx] = (char)0x20;
        }

        return;
}

/*man
 *--------------------------------------------------------------------
 *함수이름: DaouEncrypt()
 *개요    : 다우페이 전용 암호화
 *
 *인수    : char        	*sInput      -> 입력용 : source string
 *          char        	*sOutput     -> 출력용 
 *          unsigned char 	*sKey        -> 입력용 : option string
 *리턴값  : SUCC or FAIL 
 *부수효과:
 *문제점  :
 *---------------------------------------------------------------------
 */
/* 암호화 */

int DaouEncrypt( char *sInput, char *sOutput, char *sKey ) {

	AES_KEY cypher_key;
	encrypt_iv[0] = 0x26; encrypt_iv[1] = 0x38; encrypt_iv[2] = 0x33; encrypt_iv[3] = 0x63;
	encrypt_iv[4] = 0x6C; encrypt_iv[5] = 0x69; encrypt_iv[6] = 0x65; encrypt_iv[7] = 0x6E;
	encrypt_iv[8] = 0x74; encrypt_iv[9] = 0x62; encrypt_iv[10] = 0x69; encrypt_iv[11] = 0x7A;
	encrypt_iv[12] = 0x31; encrypt_iv[13] = 0x33; encrypt_iv[14] = 0x24; encrypt_iv[15] = 0x21;
	encrypt_iv[16] = 0x00;




	char sWholeInput[BUFFERZISE]={0,};
	unsigned char sResult[BUFFERZISE] ={0,};
	char sDaouKey[16+1]={0,};

	int iPaddingSize;
	char *piv;

	memset(sWholeInput, 0x00, sizeof(sWholeInput));
	memset(sResult, 0x00, sizeof(sResult));
	memset(sDaouKey, 0x00, sizeof(sDaouKey));
	if( !strcmp(sKey, "") )
	{
		sprintf(sDaouKey, "%04s", daoukey);
		piv = iv;
	}
	else if( strlen( sKey) == 8 )
	{
		sprintf(sDaouKey, "%08s%08s", daoukey, sKey);
		piv = iv;
	}
	else if( strlen( sKey) == 16)
	{
		sprintf(sDaouKey, "%016s", sKey);
		piv = encrypt_iv;
	}
	else
		return FAIL;

	AES_set_encrypt_key((unsigned char *)sDaouKey, 128, &cypher_key);
	strcpy(sWholeInput, sInput);
	iPaddingSize = 16 - ((int)strlen(sWholeInput)%16);
	st_AddPadding(sWholeInput, iPaddingSize);

	AES_cbc_encrypt((unsigned char *)sWholeInput, sResult, strlen(sWholeInput), &cypher_key, piv, AES_ENCRYPT);

	// strlen(sWholeInput) : sometimes encrypted data contains null
	_biz_str2hexn(sResult, sOutput, strlen(sWholeInput));
	return SUCC;
}

/*man
 *--------------------------------------------------------------------
 *함수이름: DaouDecrypt()
 *개요    : 다우페이 전용 복호화
 *
 *인수    : char        	*sInput      -> 입력용 : source string
 *          char        	*sOutput     -> 출력용
 *          char 		*sKey        -> 입력용 : option string
 *리턴값  : SUCC or FAIL
 *부수효과:
 *문제점  :
 *---------------------------------------------------------------------
 */
/* 복호화 */

int DaouDecrypt(char *sInput, char *sOutput, char *sKey) {
    AES_KEY cypher_key;
	char sWholeInput[BUFFERZISE];
	unsigned char sResult[BUFFERZISE];
	char sDaouKey[16+1];
	int i;
	
	char *piv;

	memset(sWholeInput, 0x00, sizeof(sWholeInput));
	memset(sResult, 0x00, sizeof(sResult));

	_biz_hex2str(sInput, sWholeInput);

	memset(sDaouKey, 0x00, sizeof(sDaouKey));
	if( !strcmp(sKey, "") )
	{
		sprintf(sDaouKey, "%04s", daoukey);
		piv = iv;
	}
	else if( strlen( sKey) == 8 )
	{
		sprintf(sDaouKey, "%08s%08s", daoukey, sKey);
		piv = iv;
	}
	else if( strlen( sKey) == 16)
	{
		sprintf(sDaouKey, "%s", encrypt_key);
		piv = encrypt_iv;
	}
	else
		return FAIL;

	AES_set_decrypt_key((unsigned char *)sDaouKey, 128, &cypher_key);
	// strlen(sInput)/2 : sometimes, Input contains NULL in cipher text.
	AES_cbc_encrypt((unsigned char *)sWholeInput, sResult, strlen(sInput)/2, &cypher_key, piv, AES_DECRYPT);

	st_cutLastPadding((char *)sResult);
	strcpy(sOutput, (char *)sResult);

	return SUCC;
}

