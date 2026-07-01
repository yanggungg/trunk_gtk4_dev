#include "qriostr.h"

void NonTailSpace(char *str)
{
	int i, length;

	length = strlen(str);

	for(i = length-1; i >= 0; i--)
	{
		if(isspace(str[i]) || iscntrl((int) str[i])) str[i] = '\0';
		else break;
	}
}


void NonSpace(char *str)
{
	int i, j, length;
	int startpos = 0;

	NonTailSpace(str);

	i = j = 0;
	length = strlen(str);

	for( i = 0; i < length; i++ )
	{
		if(isspace((int) str[i])) continue;
		else
		{
			startpos = i;
			break;
		}
	}

	for(i = startpos, j = 0; i<length; i++, j++) str[j] = str[i];

	str[j] = '\0';
}


char* strlower(char *buff)
{
	char *p, ch;
	p = buff;

	while(*p)
	{
		ch = *p;
		if (ch >= 'A' && ch <= 'Z') *p = tolower(ch);
		p++;
	}
	return (buff);
}


char *strupper(char *buff)
{
	char *p, ch;
	p = buff;

	while(*p)
	{
		ch = *p;
		if (ch >= 'a' && ch <='z')
			*p = toupper(ch);
		p++;
	}
	return buff;
}


int GetNickNameAndDomain(char *fullname, char *nickname, char *domain)
{
	char *strpos, *checkstr;

	checkstr = fullname;

	/* get nickname */
	strpos = strstr(checkstr, "@");
	if(strpos == NULL) return -1;

	strncpy(nickname, fullname, (checkstr - fullname));
	strlower(nickname);
	strpos++;

	/* get domain */
	strncpy(domain, strpos, strlen(strpos));
	strlower(domain);

	return 1;
}


char *ExpandQuote(char *buff)
{
	char tar_buff[512];
	int i = 0;
	char* p;

	p = buff;
	memset(tar_buff, 0x00, sizeof(tar_buff));

	while(*p)
	{
		if (*p == 0x27 || *p == 0x5c)
			tar_buff[i++] = *p;
		else if (*p == '\r' || *p == '\n')
		{
			p++;
			continue;
		}

		tar_buff[i++] = *p;
		p++;
	}

	strcpy(buff, tar_buff);

	return buff;
}


void NonQuotation(char *str)
{
	int i, j, length;

	length = strlen(str);

	for( i = 0, j = 0; i < length; i++ )
	{
		if( (str[i] != '\"') && (str[i] != '\'') )
		{
			str[j] = str[i];
			j++;
		}
	}

	if( j < (length-1) )
	{
		for( i = length; i >= j; i-- )
			str[i] = '\0';
	}
}


char *replace_str(char *tar_buff, char *src_buff, char *src_str, char *tar_str)
{
	char *p = 0x00, *pp =0x00;

	memset( tar_buff, 0x00, sizeof(tar_buff));

	p = src_buff;

	while(1)
	{
		pp = strstr(p, src_str);
		if(pp == NULL)
		{
			strcat(tar_buff, p);
			return ((char *) tar_buff);
		}

		strncat(tar_buff, p, pp - p);
		strcat(tar_buff, tar_str);
		p = pp + strlen(src_str);
	}
}


int truncate_space(char *buf)
{
	int len, savelen;
	char *ptr;

	if(!buf) return (0);

	len = strlen(buf);
	savelen = len;
	ptr = buf + len - 1;
	while(len > 0 && *ptr == ' ')
	{
		ptr--;
		len--;
	}
	if(savelen != len)
		*++ptr = '\0';
	return len;
}

/*
 * 숫자 또는 '-' 이면 1
 */
int is_phone_number(char *p)
{
	const int MINLEN = 6;

	if (strlen(p) < MINLEN ) return 0;

	while(*p){
		if( (!isdigit((int) *p)) && (*p != '-'))
			return 0;
		p++;
	}

	return 1;
}


int omit_char(char *buf, char c)
{
	int i,j,k,cnt;

	if (!buf[0])
		return (0);
	(void)truncate_space(buf);

	cnt = 0;
	i = j = 0;
	while (buf[i] != (int) NULL ) {
		if (buf[i] != c) {
			i++;
			continue;
		}
		j = i;
		k = i + 1;
		while (buf[k] != (int) NULL ) {
			buf[j++] = buf[k++];
		}
		buf[j] = (int) NULL;
		cnt++;
	}
	buf[i] = (int) NULL;

	return (cnt);
}


/*
 * 숫자 이면 1
 */
int is_mobile_phone_number(char *p)
{
	const int MINLEN = 10;
	const int MAXLEN = 11;

	if (strlen(p) < MINLEN ) return 0;
	if (strlen(p) > MAXLEN ) return 0;

	while(*p){
		if( (!isdigit((int) *p)))
			return 0;
		p++;
	}

	return 1;
}


const char *MOBILE[] = {"010", "011", "016", "017", "018", "019", NULL };
int IsMobile(char *dest_phone)
{
	int i;
 	char tmp[4];
	int flag = 0;

	if ( !is_mobile_phone_number(dest_phone) ) {
		return (flag);
	}

	memset (tmp, 0x00, sizeof(tmp));
	for (i =0; MOBILE[i] != NULL; i ++ ) {
		strncpy(tmp, dest_phone, 3);
		if (!strcmp(tmp, MOBILE[i])) {
			flag = 1;
			break;
		}
	}
	return (flag);
}


void MakeOnlyNumber(char *str)
{
	int i,j;
	int len;
	char tmp_str[128];

	truncate_space( str );
	len = strlen( str );
	for( i=0, j=0; i < len; i++ ){
		if( str[i] >= '0' && str[i] <= '9' ){
			tmp_str[j] = str[i];
			j++;
		}
	}
	tmp_str[j] = '\0';

	strcpy( str, tmp_str );
}


int ParsingChar(char *buf, char **parr, char delmter)
{
	int bufc;
	int strc;

	bufc = 0;
	strc = 0;

		*parr = buf;
	while(*buf != (int) NULL) {
		if (*buf != delmter) {
			buf++;
			strc++;
			continue;
		}

		if(*(buf +1) != (int) NULL) {
			*buf++ = (int) NULL;
			*++parr = buf;

			bufc++;
			strc = 0;
		} else {
			*buf++ = (int) NULL;
			break;
		}
	}
	bufc++;
	return(bufc);
}


int str_search(char *bffrs, char *s)
{
	int ml,seq;

	ml = strlen(s);

	if( strlen( bffrs ) < ml ) return -1;

	for (seq = 0;seq <= (strlen(bffrs) - ml);seq++) {
		if (!strncmp(bffrs + seq,s,ml))
			return (seq);
	}
	return (-1);
}


int str_rsearch(char *bffrs, char *s)
{
	int ml,seq;

	ml = strlen(s);
	for (seq = (strlen(bffrs) - ml);seq > 0;seq--) {
		if (!strncmp(bffrs + seq,s,ml))
			return (seq);
	}
	return (-1);
}


int GetKeyValue(char *data, char *key, char *value)
{
	int pos;
	char end_str[64];
	char tmp_str[2056];

	pos = str_search( data, key );

	if( pos < 0 ) return -1;

	memset( tmp_str, 0x00, sizeof( tmp_str ) );

	strcpy( tmp_str, &data[pos + strlen( key ) ] );
	if( !strncmp( tmp_str, "<<", 2 ) ){
		strcpy( end_str, &tmp_str[2] );
		pos = str_search( tmp_str, end_str );

		if( pos < 0 ) return -1;
		tmp_str[pos] = '\0';
	} else {
		if( index( tmp_str, '\r' ) != NULL )
			*index( tmp_str, '\r' ) = '\0';
		if( index( tmp_str, '\n' ) != NULL )
			*index( tmp_str, '\n' ) = '\0';
	}

	strcpy( value, tmp_str );

	return 1;
}


char *replaceAll(char *s, const char *olds, const char *news)
{
	char *result, *sr;
	size_t i, count = 0;
	size_t oldlen = strlen(olds);
	size_t newlen = strlen(news);

	if(oldlen < 1)
		return s;

	if (newlen != oldlen) {
		for (i = 0; s[i] != '\0';) {
			if (memcmp(&s[i], olds, oldlen) == 0)
				count++, i += oldlen;
			else
				i++;
		}
	} else {
		i = strlen(s);
	}
	result = (char *) malloc(i + 1 + count * (newlen - oldlen));
	if (result == NULL) return NULL;

	sr = result;
	while (*s) {
		if (memcmp(s, olds, oldlen) == 0) {
			memcpy(sr, news, newlen);
			sr += newlen;
			s  += oldlen;
		} else
			*sr++ = *s++;
	}
	*sr = '\0';

	return result;
}
