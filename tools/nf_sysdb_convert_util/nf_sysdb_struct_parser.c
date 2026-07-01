#include "main.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BASE_PATH 			""
#define OUTPUT_FILENAME 	"nf_sysdb_convert_struct_info.h"
#define INPUT_FILENAME 		"../../data/nf_sysdb.conf"

const char *_sysdb_array_item[] = {
	"~~dummy~~",
	"sys.info.ptz.P",
	"sys.info.keyctrl.K",
	"disk.inrec.I",
	"disk.arch.A",
	"disk.extrec.E",
	"disk.list.L",
	"cam.C",
	"cam.ptz.P",
	"usr.grp.G",
	"usr.U",
	"alarm.sensor.S",
	"alarm.motion.M",
	"act.relay.R",
	"disp.main.M",
	"disp.spot.S",
	"rec.motion.M",
	"rec.alarm.A",
	"ipcam.C",
	"iprec.motion.M",
	"iprec.alarm.A",
	NULL
};

#define _sysdb_array_item_cnt  (sizeof(_sysdb_array_item) / sizeof(char *))

char _sysdb_array_output[_sysdb_array_item_cnt][1024*128];
char *_sysdb_array_output_cur[_sysdb_array_item_cnt];
int _sysdb_array_size[_sysdb_array_item_cnt];
int _sysdb_array_idx = 0;

char output_buff[1024*128] = {0,};
char *output_curr;


const char *_sysdb_category[] = {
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
	NULL
};

#define _sysdb_category_cnt  (sizeof(_sysdb_category) / sizeof(char *))

int is_in_arr_str( const char *arr_str[], const char *str);


static void _def_start_element_handler(GMarkupParseContext *context, const gchar *element_name,
						const gchar **attribute_names,	const gchar **attribute_values,
						gpointer user_data,	GError  **error);

static void _arr_start_element_handler(GMarkupParseContext *context, const gchar *element_name,
						const gchar **attribute_names,	const gchar **attribute_values,
						gpointer user_data,	GError  **error);

static void _end_element_handler(GMarkupParseContext *context,	const gchar *element_name,
									gpointer user_data, GError **error);
static void	_error_handler(GMarkupParseContext *context, GError *error,
		                   gpointer  user_data);

static int _load_xml(GMarkupParser *parser, const gchar *filename, const gchar *category);
static void indent (int extra);

extern void make_large_name(char* struct_name, char* large_name);

void make_f_name(char* struct_name)
{
	size_t len;
	int i;

	len = strlen(struct_name);
	for(i = 0; i<len;i++)
	{
		if(struct_name[i] == '.')
			struct_name[i] = '_';
			
	}
}	

/* sysdb xml data parser */
static const GMarkupParser def_parser = {
		_def_start_element_handler,
		_end_element_handler,
		NULL, //_text_handler,
		NULL, //_passthrough_handler,
		_error_handler
};

static const GMarkupParser arr_parser = {
		_arr_start_element_handler,
		_end_element_handler,
		NULL, //_text_handler,
		NULL, //_passthrough_handler,
		_error_handler
};

static FILE* fp;

static int
_load_xml(GMarkupParser *parser, const gchar *filename, const gchar *category)
{   
	gchar *contents;
	gsize  length;
	GError *error;
	GMarkupParseContext *context;

    //g_message("%s", __FUNCTION__);
	error = NULL;
	
	if (!g_file_get_contents (filename, &contents, &length, &error))
    {
	    g_warning("%s\n", error->message);
    	g_error_free (error);
	    g_free(contents);
    	return -1;
	}
	
	g_message("fileopen name[%s] len[%d] category[%s]", filename, length, category);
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

gboolean
nf_sysdb_struct_parsing( )
{

	char **key;
	
//	fp = fopen( BASE_PATH OUTPUT_FILENAME,"w");
	fp = fopen( OUTPUT_FILENAME ,"w");
	if(fp == NULL)
	{
		g_warning("%s fopen error fp [%d]\n", __FUNCTION__, fp);
		return 0;
	}	


	fprintf(fp, "#ifndef __NF_SYSDB_CONVERT_STRUCT_INFO_H__\n");
	fprintf(fp, "#define __NF_SYSDB_CONVERT_STRUCT_INFO_H__\n\n");

#if 1
	key = _sysdb_array_item;
	++key;

	_sysdb_array_idx = 1;	
		
	while(*key)
	{	
		char tmp[128] = {0,};
		char struct_name[128] = {0,};

		int key_len = strlen(*key);
		
		_sysdb_array_output_cur[_sysdb_array_idx] = _sysdb_array_output[_sysdb_array_idx];
		make_large_name(*key, struct_name);
		
		snprintf(tmp, sizeof(tmp), "%s0.", *key);
							
//		g_warning("key[%s] %s [%d] ===============\n", *key, struct_name, _sysdb_array_idx);
	
		_sysdb_array_output_cur[_sysdb_array_idx] 
			+= sprintf( _sysdb_array_output_cur[_sysdb_array_idx], 
						"typedef struct _SYSDB_%*.*s_ARR_T {\n",key_len-2, key_len-2, struct_name);
	
		_load_xml( &arr_parser, BASE_PATH INPUT_FILENAME , tmp);

		_sysdb_array_output_cur[_sysdb_array_idx] 
			+= sprintf( _sysdb_array_output_cur[_sysdb_array_idx], 
						"} SYSDB_%*.*s_ARR;\n\n", key_len-2, key_len-2 ,struct_name);
								
//		printf("%s", &_sysdb_array_output[_sysdb_array_idx][0] );
		fprintf(fp, "%s", &_sysdb_array_output[_sysdb_array_idx][0] );

		key++;		
		_sysdb_array_idx++;
		
	}
#endif

#if 1
	key =_sysdb_category;
	while(*key)
	{	
		char tmp[128] = {0,};
		char struct_name[128] = {0,};
		
		output_curr = output_buff;
		
		memset(output_buff, 0x00, sizeof(output_buff));
		
		make_large_name(*key, struct_name);
		
		snprintf(tmp, sizeof(tmp), "%s.", *key);

//		g_warning("key[%s] %s ===============\n", *key, struct_name);

		output_curr	+= sprintf( output_curr, 
						"typedef struct _SYSDB_%s_T {\n", struct_name);
								
		_load_xml( &def_parser, BASE_PATH INPUT_FILENAME , tmp);

		output_curr	+= sprintf( output_curr, 
						"} SYSDB_%s;\n\n", struct_name);
						
//		printf("%s", &output_buff[0] );
		fprintf(fp, "%s", &output_buff[0] );
														

		key++;
	}
#endif				

	fprintf(fp, "#endif\n\n");	
	fclose(fp);
	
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
_def_start_element_handler  (GMarkupParseContext *context,
                        const gchar         *element_name,
                        const gchar        **attribute_names,
                        const gchar        **attribute_values,
                        gpointer             user_data,
                        GError             **error)
{   
	int i=0;
	const gchar *key=NULL,*type=NULL,*min=NULL,*max=NULL;
	const gchar *val=NULL;
	int cate_len = 0;
	int array_key_idx = 0;
	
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
						element_name, attribute_names[i],	line_number, char_number);
		}
		i++;
	}
			
	if(  !key || !type || !min || !max || !val )
	{
		g_warning("null attr!! key=%s type=%s min=%s max=%s val=%s", key,type,min,max,val);
		return;
	}
	
	cate_len = strlen(user_data);

	if(strncmp(user_data, key, cate_len) != 0 )
		return;
		
	if( array_key_idx = is_in_arr_str(_sysdb_array_item, key) ) {
		static char chk_point[128] = {0,};		
		static int len = sizeof(chk_point);
		static int imax = 0;
		
		if( strncmp(chk_point, key, len) != 0 )
		{	
			char tmp_key[128] = {0,};
			char tmp_lname[128] = {0,};
					
			memset(chk_point, 0x00, sizeof(chk_point));
			len = strlen( _sysdb_array_item[array_key_idx] );			
			strncpy( chk_point, key, len);

//			g_message("!! key=%-32s type=%-8s min=%5s max=%5s val=%-16.16s", key,type,min,max,val);			
			
			imax = strtol(max, NULL,0);

			printf("imax : %d 	max : %s	cp: %s\n", imax, max, chk_point);

			snprintf( tmp_key, sizeof(tmp_key),"%s0.", _sysdb_array_item[array_key_idx]);
			
			make_large_name(_sysdb_array_item[array_key_idx], tmp_lname);
			
			//printf("%s", &_sysdb_array_output[array_key_idx][0] );

			output_curr	+= sprintf( output_curr, 
						"    unsigned int f_%cCNT;\n",  _sysdb_array_item[array_key_idx][len-1]);
			output_curr	+= sprintf( output_curr, 
						"    SYSDB_%*.*s_ARR   arr_%c[%d];\n",len-2,len-2, tmp_lname, _sysdb_array_item[array_key_idx][len-1]+32, imax);
		}		
		
	}else{
//		g_message("   key=%-32s type=%-8s min=%5s max=%5s val=%-16.16s", key,type,min,max,val);			

		make_f_name(key);
		if( strcmp(type, "STRING") == 0 )
		{	
			int	imax = strtol( max, NULL,0);
			
			output_curr	+= sprintf( output_curr, 
							"    char         f_%s[%d];\n",&key[cate_len], imax);
	
		} else if( strcmp(type, "UINT") == 0 || strcmp(type, "BOOL") == 0){	
	
			output_curr	+= sprintf( output_curr, 
							"    unsigned int f_%s;\n",&key[cate_len]);
			
		} else if( strcmp(type, "INT") == 0 ){	
	
			output_curr	+= sprintf( output_curr, 
							"    int          f_%s;\n",&key[cate_len]);
			
		}
		
	}
}

static void
_arr_start_element_handler  (GMarkupParseContext *context,
                        const gchar         *element_name,
                        const gchar        **attribute_names,
                        const gchar        **attribute_values,
                        gpointer             user_data,
                        GError             **error)
{   
	int i=0;
	const gchar *key=NULL,*type=NULL,*min=NULL,*max=NULL;
	const gchar *val=NULL;
	int cate_len = 0;
	char *array_key;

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
						element_name, attribute_names[i],	line_number, char_number);
		}
		i++;
	}
			
	if(  !key || !type || !min || !max || !val )
	{
		g_warning("null attr!! key=%s type=%s min=%s max=%s val=%s", key,type,min,max,val);
		return;
	}
	
	cate_len = strlen(user_data);

	if(strncmp(user_data, key, cate_len) != 0 )
		return;

//	g_message (" user_data : %s		key : %s",user_data, key);	
//	g_message("   key=%-32s type=%-8s min=%5s max=%5s val=%-16.16s", key,type,min,max,val);			

	make_f_name(key);	
	
	printf("key : %s\n", key);	
	if( strcmp(type, "STRING") == 0 )
	{	
		int	imax = strtol( max, NULL,0);
		
		_sysdb_array_output_cur[_sysdb_array_idx] 
			+= sprintf( _sysdb_array_output_cur[_sysdb_array_idx], 
						"    char         f_%s[%d];\n",&key[cate_len], imax);

	} else if( strcmp(type, "UINT") == 0 || strcmp(type, "BOOL") == 0){	

		_sysdb_array_output_cur[_sysdb_array_idx] 
			+= sprintf( _sysdb_array_output_cur[_sysdb_array_idx], 
						"    unsigned int f_%s;\n",&key[cate_len]);
		
	} else if( strcmp(type, "INT") == 0 ){	

		_sysdb_array_output_cur[_sysdb_array_idx] 
			+= sprintf( _sysdb_array_output_cur[_sysdb_array_idx], 
						"    int          f_%s;\n",&key[cate_len]);
		
	}

	_sysdb_array_size[_sysdb_array_idx] += 4;
}

int is_in_arr_str( const char *arr_str[], const char *str)
{
	int idx = 0;
	int len = 0;	
	while( *arr_str )
	{			
		len = strlen(*arr_str);

		//printf("%s %d\n", *arr_str, len);
		
		if(strncmp(*arr_str, str, len) == 0)
			return idx;
			
		arr_str++;
		idx++;
	}	
	return 0;
}
