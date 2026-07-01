#ifndef __QRIOSTR_H__
#define __QRIOSTR_H__

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <strings.h>

void NonTailSpace(char *);
void NonSpace(char *);
char* strlower(char *);
char *strupper(char *);
int GetNickNameAndDomain(char *, char *, char *);
char *ExpandQuote(char *);
void NonQuotation(char *);
char *replace_str(char *, char *, char *, char *);
int truncate_space(char *);
int is_phone_number(char *);
int omit_char(char *, char);
int is_mobile_phone_number(char *);
int IsMobile(char *);
void MakeOnlyNumber(char *);
int ParsingChar(char *, char **, char);
int str_search(char *, char *);
int str_rsearch(char *, char *);
int GetKeyValue(char *, char *, char *);
char *replaceAll(char *, const char *, const char *);

#endif
