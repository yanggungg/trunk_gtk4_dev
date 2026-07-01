#include <glib.h>
#include <glib-object.h>

#define NF_SYSDB_CONVERT_MAX_PARAM    512
#define TRUE	1
#define FALSE	0
typedef enum _SYSDB_TYPE_E
{
	SYSDB_TYPE_NULL		=0,
	SYSDB_TYPE_INT		=1,
	SYSDB_TYPE_UINT		=2,
	SYSDB_TYPE_STRING	=3,
	SYSDB_TYPE_BOOL 	=4
}SYSDB_TYPE;

typedef struct _SYSDB_CONVERT_TABLE_T
{
	char    *prop_name;
	int     val_type;
	int     idx;
	int     strlen;
} SYSDB_CONVERT_TABLE;


gboolean nf_sysdb_struct_parsing();
gboolean nf_sysdb_table_parsing();

