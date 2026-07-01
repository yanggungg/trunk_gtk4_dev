#include "main.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <stdarg.h>

#define ARRAY_MAX 256

#define CONVERT_TABLE_PATH "./nf_sysdb_convert_table.h"
#define CONVERT_PATH "./nf_sysdb_convert.h"
#define SYSDB_CONF_PATH	"../../data/nf_sysdb.conf"

static void _start_element_handler(GMarkupParseContext *context, const gchar *element_name,
						const gchar **attribute_names,	const gchar **attribute_values,
						gpointer user_data,	GError  **error);

static void _end_element_handler(GMarkupParseContext *context,	const gchar *element_name,
									gpointer user_data, GError **error);
static void	_error_handler(GMarkupParseContext *context, GError *error,
		                   gpointer  user_data);

static int _load_xml(GMarkupParser *parser, const gchar *filename, const gchar *category);
static void indent (int extra);
void make_large_name(char* struct_name, char* large_name);

/* sysdb xml data parser */
static const GMarkupParser def_parser = {
		_start_element_handler,
		_end_element_handler,
		NULL, //_text_handler,
		NULL, //_passthrough_handler,
		_error_handler
};

const char *_sysdb_table_item[] = {
	"start",
	"sys",   
	"net",    
	"audio",  
	"disk",
	"cam",
	"usr",
	"alarm",
	"act",
	"disp",
	"rec",
	"ipcam",
	"iprec",
	"end",
	NULL
};

/*
static char *sysdb_item[] = {
{   
	"SYSDB_TYPE_INT",
	"SYSDB_TYPE_UINT",
	"SYSDB_TYPE_STRING",
	"SYSDB_TYPE_BOOL"
};
*/
#define STRUCT_MAX_CNT	14

char *_sysdb_table_output[STRUCT_MAX_CNT][1024*128];
char *_sysdb_table_output_cur[STRUCT_MAX_CNT];
char *_sysdb_cate_output[STRUCT_MAX_CNT];
int _sysdb_table_idx = 0;
int offs=0;
char *type_int_name = "SYSDB_TYPE_INT";
char *type_str_name = "SYSDB_TYPE_STRING";
char *type_uint_name = "SYSDB_TYPE_UINT";
char *type_bool_name = "SYSDB_TYPE_BOOL";
char *type_null_name = "SYSDB_TYPE_NULL";

static int
_load_xml(GMarkupParser *parser, const gchar *filename, const gchar *category)
{   
	gchar *contents;
	gsize  length;
	GError *error;
	GMarkupParseContext *context;

    g_message("%s", __FUNCTION__);
	error = NULL;
	
	if (!g_file_get_contents (filename, &contents, &length, &error))
    {
	    g_warning("%s\n", error->message);
    	g_error_free (error);
	    g_free(contents);
    	return -1;
	}
	
	g_message("fileopen name[%s] len[%d]", filename, length);
	context = g_markup_parse_context_new (parser, 0, (gpointer)category, NULL);

	if (!g_markup_parse_context_parse (context, contents, length, (gpointer)category))
	{
		g_markup_parse_context_free (context);
		g_free(contents);
		return -2;
	} 
     
	if (!g_markup_parse_context_end_parse (context, NULL))
	{
        g_markup_parse_context_free (context);
        g_free(contents);
        return -3;
	}
	
	g_markup_parse_context_free (context);

	g_free(contents);
	return 1;
}

static int      depth = 0;

static void
indent (int extra)
{
	int i = 0;
	while (i < depth)
	{
		fputs ("  ", stdout);
		++i;
	}
}

static void
_end_element_handler(GMarkupParseContext *context,	const gchar *element_name,
          				 	gpointer user_data, GError **error)
{
	//  g_message("%s", __FUNCTION__);
	#ifdef DEBUG_SYSDB_LOAD
    	--depth;
		indent (0);
    //printf ("END '%s'\n", element_name);
	#endif
}

static void
_error_handler          (GMarkupParseContext *context,
                      GError              *error,
                      gpointer             user_data)
{
     fprintf (stderr, " %s\n", error->message);
}

static void
_start_element_handler  (GMarkupParseContext *context,
                        const gchar         *element_name,
                        const gchar        **attribute_names,
                        const gchar        **attribute_values,
                        gpointer             user_data,
                        GError             **error)
{   
	int i=0;
	gchar tmp[64] = {0,};
	const gchar *key=NULL,*type=NULL,*min=NULL,*max=NULL;
	const gchar *val=NULL;

	GValue      *tmp_value = NULL;
	GParamSpec  *tmp_pspec = NULL;

	if( strcasecmp( element_name, "item") )
    {
	    return;
	}

#ifdef DEBUG_SYSDB_LOAD
    indent (0);
	printf ("ELEMENT '%s'\n", element_name);
	++depth;
	i = 0;
	
	while (attribute_names[i] != NULL)
	{
		indent (1);
		printf ("%s=\"%s\"\n",
                    attribute_names[i],
                    attribute_values[i]);
        ++i;
    }
    --depth;
    ++depth;
#endif
 
 
     i = 0;
	while (attribute_names[i] != NULL)
    {
		if( !strcasecmp( attribute_names[i], "key") )
	        key = attribute_values[i];
		else if( !strcasecmp( attribute_names[i], "type") )
        	type = attribute_values[i];
		else if( !strcasecmp( attribute_names[i], "min") )
	        min = attribute_values[i];
		else if( !strcasecmp( attribute_names[i], "max") )
	        max= attribute_values[i];
		else if( !strcasecmp( attribute_names[i], "val") )
	        val = attribute_values[i];
		else{
			gint line_number, char_number;
			g_markup_parse_context_get_position (context, &line_number, &char_number);
			g_message("unknown attribute [%s][%s] on line %d char %d",
			element_name, attribute_names[i],
			line_number, char_number);
		}
		i++;
	}
	
	if(  !key || !type || !min || !max || !val )
	{
		g_warning("null attr!! key=%s type=%s min=%s max=%s val=%s\n", key,type,min,max,val);
		return;
	}

//	if(strcmp((char*)user_data, "start") ==0)
//		g_message("user data [%s]", (char *)user_data);
//	g_print("key : %s\n", key);

	sprintf(tmp , "\"%s\"", key);
	if(strncmp(key, user_data, strlen(user_data)) == 0)
	{		
//		char **type_item = _sysdb_type_item;
		
		if(strcmp(type,"STRING") == 0)
		{
			_sysdb_table_output_cur[_sysdb_table_idx] += sprintf(_sysdb_table_output_cur[_sysdb_table_idx],
						"		{%-27s,	%30s,	%7d,	%5s},\n",tmp, type_str_name, offs, max);
			offs += atoi(max);
		}
		else if(strcmp(type, "BOOL") == 0)
		{
			_sysdb_table_output_cur[_sysdb_table_idx] += sprintf(_sysdb_table_output_cur[_sysdb_table_idx],
						"		{%-27s,	%30s,	%7d,	%5d},\n",tmp, type_bool_name, offs, 0);
			offs += 4;	
		}
		else if(strcmp(type,"UINT") ==0)
		{
			_sysdb_table_output_cur[_sysdb_table_idx] += sprintf(_sysdb_table_output_cur[_sysdb_table_idx],
						"		{%-27s,	%30s,	%7d,	%5d},\n",tmp, type_uint_name, offs, 0);
			offs += 4;	
		}
		else if(strcmp(type,"INT") ==0)
		{
			_sysdb_table_output_cur[_sysdb_table_idx] += sprintf(_sysdb_table_output_cur[_sysdb_table_idx],
						"		{%-27s,	%30s,	%7d,	%5d},\n",tmp, type_int_name, offs, 0);
			offs += 4;	
		}

	}
	else
		;
}

gboolean
nf_sysdb_table_parsing()
{
	gboolean ret;
	FILE *fp;
	char **key;
	gint cnt = 0, i;
	
	g_message("%s called", __FUNCTION__);
	fp = fopen(CONVERT_TABLE_PATH,"w");

	if(fp == 0)
	{
		g_warning("%s fopen error fp [%d]\n", __FUNCTION__, fp);
		return 0;
	}

	key = _sysdb_table_item;

	while(*key)
	{
		_sysdb_table_output_cur[_sysdb_table_idx] = &_sysdb_table_output[_sysdb_table_idx];
		if(strcmp(*key, "start") == 0)
		{
			_sysdb_table_output_cur[_sysdb_table_idx] += sprintf(_sysdb_table_output_cur[_sysdb_table_idx], 
								"#ifndef __NF_SYSDB_CONVERT_TABLE_INFO_H__\
								\n#define __NF_SYSDB_CONVERT_TABLE_INFO_H__\
								\n\n#include \"nf_sysdb_convert.h\"\
								\n\nconst SYSDB_CONVERT_TABLE _sysdb_convert_table[][NF_SYSDB_CONVERT_MAX_PARAM] =\
								\n{\n");
			fprintf(fp, "%s", &_sysdb_table_output[_sysdb_table_idx][0]);
		}
		else if(strcmp(*key, "end") == 0)
		{
			_sysdb_table_output_cur[_sysdb_table_idx] += sprintf(_sysdb_table_output_cur[_sysdb_table_idx],
				   	"	{\n		{\"NULL\"                     ,	%30s,	%7d, 	%5d}\n	}\n};\n\n", type_null_name, 0, 0);

			_sysdb_table_output_cur[_sysdb_table_idx] += sprintf(_sysdb_table_output_cur[_sysdb_table_idx],
					"const gchar *_sysdb_convert_cate_str[] = {\n");
			for(i = 0; i < cnt; i++)
			{
				_sysdb_table_output_cur[_sysdb_table_idx] += sprintf(_sysdb_table_output_cur[_sysdb_table_idx],
						"	\"%-10s\",//%d\n", _sysdb_cate_output[i],i);
			}
			_sysdb_table_output_cur[_sysdb_table_idx] += sprintf(_sysdb_table_output_cur[_sysdb_table_idx],
					"	\"NULL      \",//%d\n};\n\n#endif\n\n", i);

			fprintf(fp, "%s", &_sysdb_table_output[_sysdb_table_idx][0]);

		}
		else
		{
			_sysdb_cate_output[cnt] = (char*)malloc(strlen(*key)+1);

			make_large_name(*key, _sysdb_cate_output[cnt]);
				
			_sysdb_table_output_cur[_sysdb_table_idx] += sprintf(_sysdb_table_output_cur[_sysdb_table_idx],
																"	{//%d\n", cnt);
			ret = _load_xml( &def_parser, SYSDB_CONF_PATH , *key);
			g_return_val_if_fail ( ret , FALSE);
			_sysdb_table_output_cur[_sysdb_table_idx] += sprintf(_sysdb_table_output_cur[_sysdb_table_idx],
				   	"		{\"NULL\"                     ,	%30s,	%7d, 	%5d}\n	},\n\n", type_null_name, 0, 0);
			fprintf(fp, "%s", &_sysdb_table_output[_sysdb_table_idx][0]);
			cnt++;
		}

		key++;
		_sysdb_table_idx++;
		offs = 0;
	}
	
	close(fp);

	fp = fopen(CONVERT_PATH,"w");

	fprintf(fp, "%s","#ifndef __NF_SYSDB_CONVERT_H__\n#define __NF_SYSDB_CONVERT_H__\n\n");
	fprintf(fp, "%s", "typedef enum _SYSDB_TYPE_E\n{\n");
	fprintf(fp, "	%-23s =0,\n", type_null_name);
	fprintf(fp, "	%-23s =1,\n", type_int_name);
	fprintf(fp, "	%-23s =2,\n", type_uint_name);
	fprintf(fp, "	%-23s =3,\n", type_str_name);
	fprintf(fp, "	%-23s =4\n}SYSDB_TYPE;\n\n", type_bool_name);

	fprintf(fp, "%s", "#define NF_SYSDB_CONVERT_MAX_PARAM    1024\n\n");

	fprintf(fp, "%s", "typedef struct _SYSDB_CONVERT_TABLE_T\n{\n");
	fprintf(fp, "%s", "	char    *prop_name;\n");
	fprintf(fp, "%s", "	int     val_type;\n");
	fprintf(fp, "%s", "	int     idx;\n");
	fprintf(fp, "%s", "	int     strlen;\n}SYSDB_CONVERT_TABLE;\n\n");

	fprintf(fp, "%s", "extern const gchar *_sysdb_convert_cate_str[];\n\n");
	fprintf(fp, "%s", "typedef enum _NF_SYSDB_CONVERT_TYPE_E\n{\n");
	for(i = 0; i < cnt; i++)
		fprintf(fp, "	NF_SYSDB_CONVERT_TYPE_%-20s=%d,\n", _sysdb_cate_output[i], i);

	fprintf(fp, "%s","	NF_SYSDB_CONVERT_TYPE_NR\n}NF_SYSDB_CONVERT_TYPE_E;\n\n");
	fprintf(fp, "%s", "#endif\n\n");

	for(i = 0; i < cnt; i++)
		free(_sysdb_cate_output[i]);

	close(fp);
	return ret;
}

void make_large_name(char* struct_name, char* large_name)
{
	size_t len;
	int i;

	g_print("struct_name : %s\n", struct_name);
	len = strlen(struct_name);
	for(i = 0; i<len;i++)
	{
		if(struct_name[i] == '.')
			large_name[i] = '_';
		else
			large_name[i] = islower( struct_name[i]) ? struct_name[i] - 32 : struct_name[i];
	}
	large_name[i] = '\0';
}
