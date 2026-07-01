#ifndef __DAOUAES_H__
#define __DAOUAES_H__

/**
 * 서버로 보낼 MSG_BODY , SEND_PHONE 암호화 키정의
 * KEY   : $11bizserver13&?
 * IV	 : &83clientbiz13$!
 */


int DaouEncrypt( char *sInput, char *sOutput, char *sKey );
int DaouDecrypt(char *sInput, char *sOutput, char *sKey);

#endif
