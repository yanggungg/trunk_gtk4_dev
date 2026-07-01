
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <glib/gprintf.h>
#include <glib.h>
#include <assert.h>


#define TEXTDB_LENGTH		(5120 * 4)
#define SUPPORT_LANG_CNT	(60)


static int parse_file(FILE* fp);
static int getline(FILE * f, char *str, size_t size, size_t * len);
static int parse_line(char* str, unsigned int value_index, char* index, char* key, char* value);
static guint _check_str(char* key, char* value);
static gint _get_error_string(guint ret, char *tot_err);

int main( int argc, char *argv[])
{
    FILE* fp = NULL;
    
	fp = fopen("nf_multilang_string_utf8.txt", "r+");
	
	if (fp == NULL)	{
		printf("language file open error\n");
		return -1;
	}

	if(parse_file(fp) != 0)	{
		fclose(fp);
		return -1;
	}

	fclose(fp);

    return 0;
}

static int parse_file(FILE* fp)	
{
	char *buf;
//	char buf[10240];
	char lang[SUPPORT_LANG_CNT][1024];
	char index[1024];
	char key[1024];
	char value[1024];
	char err[512];
	char *tmp;
	
	int len = 0;
	int ret = 0;
	int lang_cnt = 0;
	int col;
    char c;
	gchar *p;
	int error = 0;
	int cnt = 0;

	FILE *log = NULL;	

	buf = malloc(TEXTDB_LENGTH);
    memset(buf, 0x00, TEXTDB_LENGTH);
	memset(index, 0x00, sizeof(index));
	memset(key, 0x00, sizeof(key));
	memset(value, 0x00, sizeof(value));

	
	//////////////////////////////////////////////////////////
	// 
	// checking carriage return
	//
	cnt = -1;
	while(1)	{
		len = 0;
//		memset(buf, 0, 10240);
 		memset(buf, 0, TEXTDB_LENGTH);
		
		ret = getline(fp, buf, TEXTDB_LENGTH, &len); 
//		printf("len = %d, cnt = %d\n", len, cnt);
		if (len >= TEXTDB_LENGTH-2) {
			printf("Error: Too many characters in line %d, (max : %d)\n", cnt, TEXTDB_LENGTH);
			free(buf);
			return -1;
		}
		++cnt;

		if(ret == 0)
		{
			if(len == 0)
				break;
		}

		p = g_strstr_len(buf, -1, "\r");
		if (p) {
			if (g_strncasecmp((gchar *)p - 3, "End", 3) != 0) {
				printf("\n\n");
				printf("ERROR: Carriage return was found.\n[%s]\n", buf);
				error = 1;
			}
		}
	}

	if (error) {
		free(buf);
		return -1;
	}

    log = fopen("./result_check_lang.log","w");	

	if (log == NULL)	{
		printf("log file create error\n");
		free(buf);
		return -1;
	}

	fseek(fp, 0, SEEK_SET);
	getline(fp, buf, TEXTDB_LENGTH, &len); 

	//////////////////////////////////////////////////////////

    printf("\n\n\n");
    while(1)
    {
		if (lang_cnt >= SUPPORT_LANG_CNT) 
		{
			printf("Error: Too many language %d, (max : %d)\n", lang_cnt, SUPPORT_LANG_CNT);
			return -1;
		}

        ret = parse_line(buf, 2+lang_cnt, index, key, value);

        if (ret == 0)
        {
        	if( strncmp(value, "End", 3) == 0 )		
                break;

            printf("check %s??(y or n)   ", value);

            c = getchar();
            while (getchar() != '\n');

            memset(lang[lang_cnt], 0, 1024);
            
            if (c == 'y')               
                strcpy(lang[lang_cnt], value);

            lang_cnt++;
        }
        else
        {
            break;
        }        
    }

    printf("\n\n\n");

	while(1)	{
		len = 0;
		memset(buf, 0, TEXTDB_LENGTH);
		
		ret = getline(fp, buf, TEXTDB_LENGTH, &len); 
		
		if(ret == 0)
		{
			if(len == 0)
				break;
		}
		else
		{
			g_warning("parse_file() : getline error\n");
			ret = -1;
			break;
		}

        for (col = 0; col < lang_cnt; col++)
        {
            if (!strlen(lang[col])) continue;
        
            ret = parse_line(buf, col+2, index, key, value);

            if (ret == 0)
            {
                ret = _check_str(key, value);

                if (ret > 0)
                {
					memset(err, 0x00, sizeof(err));					
					_get_error_string(ret, err);
					
					printf("[ error_contents ] : %s\n", err);
                    printf("[ lang ] : %s\n", lang[col]);
                    printf("[ index ] : %s\n\n", index);            

					fprintf(log, "[ error_contents ] : %s\n", err);
                    fprintf(log, "[ lang ] : %s\n", lang[col]);
                    fprintf(log, "[ index ] : %s\n\n", index); 
                }
            }
            else
            {
                ret = -2;
                break;
            }
        }
	}

	free(buf);
	fclose(log);			

	return ret;
}

static int getline(FILE * f, char *str, size_t size, size_t * len)
{
	char c;
	size_t i;
	i = 0;
	
	while (i + 1 < size) {
		if (fread(&c, sizeof(char), 1, f) == 1) {
			if( ('\\'==str[i-1]) && ('n' == c) )	{
				str[i-1] = '\n';
			} else {
				str[i++] = c;
				if ('\n' == c) {
					break;
				}
			}
		} else {
			if (ferror(f)) {
				return -1;
			} else {
				break;
			}
		}
	}
	str[i] = '\0';
	*len = i;
	return 0;
}

static int parse_line(char* str, unsigned int value_index, char* index, char* key, char* value)	
{
	char** items = NULL;
	if(value_index <= 1)	{
		printf("error> value index:[%d]\n", value_index);
		return -1;
	}

	items = g_strsplit(str, "\t", 0);
	if(items != NULL && items[0] != NULL && items[1] != NULL && items[value_index] != NULL)	{
		g_stpcpy(index, items[0]);
		g_stpcpy(key, items[1]);
		g_stpcpy(value, items[value_index]);
	} else {
		if(items != NULL)	{
			g_strfreev(items);
		}
		printf("error> str:[%s]\n", str);
		return -1;
	}
	g_strfreev(items);

	return 0;
}

static gint _get_findstr_cnt(char *p, char *find)
{
	gint cnt = 0;

    while (1) 
	{   
        p = strstr(p, find);

        if (p) {
            cnt++;
			p++;
        }
        else break;        
    }

	return cnt;
}

static gint _check_string_form(char* key, char* value)
{
	gint cnt1, cnt2;

	cnt1 = _get_findstr_cnt(key, "%s");
	cnt2 = _get_findstr_cnt(value, "%s");

	if (cnt1 != cnt2) return -1;

	return 0;
}

static gint _check_integer_form(char* key, char* value)
{
	gint cnt1, cnt2;

	cnt1 = _get_findstr_cnt(key, "%d");
	cnt1 += _get_findstr_cnt(key, "%02d");
	cnt2 = _get_findstr_cnt(key, "%d");
	cnt2 += _get_findstr_cnt(key, "%02d");

	if (cnt1 != cnt2) return -1;

	return 0;
}

static gint _check_linefeed_form(char* key, char* value)
{
    while (1) 
	{   
        value = strstr(value, "\\");

        if (value) {
            if ((value[1] != 'n') && (value[1] != ' ')) return -1;

			value++;
        }
        else break;        
    }

	return 0;
}

static guint _check_str(char *key, char *value)
{
	guint ret = 0;

	if (_check_string_form(key, value) == -1) ret |= (1 << 0);
	if (_check_integer_form(key, value) == -1) ret |= (1 << 1);
	if (_check_linefeed_form(key, value) == -1) ret |= (1 << 2);	

	return ret;
}

static gint _get_error_string(guint ret, char *tot_err)
{
	char err[16];

	memset(err, 0x00, sizeof(err));
	if (ret & (1 << 0)) strcat(err, "\"%s\"");
	if (strlen(err)) strcat(err, ", ");
	strcat(tot_err, err);

	memset(err, 0x00, sizeof(err));	
	if (ret & (1 << 1)) strcat(err, "\"%d, %02d\"");
	if (strlen(err)) strcat(err, ", ");	
	strcat(tot_err, err);

	memset(err, 0x00, sizeof(err));	
	if (ret & (1 << 2)) strcat(err, "\"\\n\"");
	if (strlen(err)) strcat(err, ", ");
	strcat(tot_err, err);

	return 0;
}

