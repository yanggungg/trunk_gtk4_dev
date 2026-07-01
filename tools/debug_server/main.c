#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <my_global.h>
#include <mysql.h>

#include "main.h"

//static function definition
static void _server_thread_func(void); 
static gint connect_to_sql_server(void);
static gint insert_query(gchar* query);

GAsyncQueue* aQueue = NULL;
static MYSQL *conn = NULL; /* pointer to connection handler */

gint main(int argc, char *argv[])
{
	gint sock;
	struct sockaddr_in ser_addr;
	struct sockaddr_in clnt_addr;
	guint cliAddrLen;
	gchar *buffer;
	gchar *ptr=NULL;
	gushort ser_port=NF_DEBUG_SERVER_PORT;
	gint recvMsgSize;

	GError *error = NULL;
	GThread *thread = NULL;

	//thread init
	if (!g_thread_supported ()) g_thread_init(NULL);
	
	//create async queue
	aQueue = g_async_queue_new();
	
	//thread create
	thread = g_thread_create((GThreadFunc) _server_thread_func, NULL, TRUE, &error);
	if(!thread){
		g_warning("%s thread cannot created..", __FUNCTION__);
		return -1;
	}

	//open sql server
	if(conn == NULL)
		connect_to_sql_server();

	if((sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP)) < 0)
	{
		g_warning("%s socket() failed", __FUNCTION__);
		return -1;
	}

	memset(&ser_addr, 0, sizeof(ser_addr));
	ser_addr.sin_family = AF_INET;
	ser_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	ser_addr.sin_port = htons(ser_port);
 
	if(bind(sock, (struct sockaddr *)&ser_addr, sizeof(ser_addr)) <0)
	{
		g_warning("%s server bind() failed..",__FUNCTION__);
		return -1;
	}
	
	for(;;)
	{
		NF_DEBUG_PACKET		header;

		cliAddrLen = sizeof(clnt_addr);
		
		g_message("%s waiting from any client server.. server port[%d]", __FUNCTION__, ser_port);
		
		memset(&header , 0x00, sizeof(header));

		if((recvMsgSize = recvfrom(sock, (void*)&header, sizeof(NF_DEBUG_PACKET), 0,
						(struct sockaddr *)&clnt_addr, &cliAddrLen)) < 0)
		{
			g_warning("%s recvfrom error", __FUNCTION__);
			return -1;
		}
		
//		g_message("%s ret[%d]",__FUNCTION__, recvMsgSize);
//		g_print("client ip [%x]\n", clnt_addr.sin_addr.s_addr);
//		g_print("client ip [%s]\n", inet_ntoa(clnt_addr.sin_addr));
		header.ipaddr=clnt_addr.sin_addr.s_addr;
//		HexDump(&header, recvMsgSize, 0);
		
		if( header.identity != NF_DEBUG_IDENTITY)
		{
			g_warning("%s IDENTITY is not same identity[%x]", __FUNCTION__, header.identity );

			return -1;
		}
		
		buffer = (gchar *)g_malloc(NF_DEBUG_PACKET_PRE_SIZE + header.size + 1 );
		if(!buffer)
		{
			g_warning("%s calloc failed size[%d]",__FUNCTION__, NF_DEBUG_PACKET_PRE_SIZE+header.size);
		}
		
		memcpy(buffer, &header, NF_DEBUG_PACKET_PRE_SIZE + header.size + 1);

		g_async_queue_push(aQueue, (gpointer)buffer);
	}
	
	/* disconnect from server */
	mysql_close (conn);
	return 0;
}

static void _server_thread_func(void)
{
	gpointer qdata = NULL;
	NF_DEBUG_PACKET *data = NULL;
	gchar **cate = category;
	time_t timestamp;
	struct sockaddr_in ser_addr;

	g_message("%s start", __FUNCTION__);
	
	while(1)
	{
		qdata = g_async_queue_pop(aQueue);
		
		if(qdata!=NULL)
		{
			data = (NF_DEBUG_PACKET *)qdata;
			g_print("********************message******************\n");
#if 1
			g_print("identity : [%x]\n", data->identity);
			g_print("size     : [%d]\n", data->size);
			
			g_return_val_if_fail ( data->type >= 0 , "NULL");
			g_return_val_if_fail ( data->type < DEBUG_SERVER_MAX_CATEGOTY , "NULL");
			
			g_print("type     : [%s]\n", cate[data->type]);
			
			timestamp = (time_t)ntohl(data->time_val.tv_sec);
			g_print("time     : %s", ctime(&timestamp));
			
			ser_addr.sin_addr.s_addr = data->ipaddr;

			g_print("ipaddr   : [%s]\n", inet_ntoa(ser_addr.sin_addr));
			g_print("tag      : [%s]\n", data->tag);
			g_print("message data :\n%*.*s\n", data->size, data->size, data->data);
#endif		
			if(data->type == NF_DEBUG_PACKET_TYPE_CMEM)
				cmem_parsing(data);
			else if(data->type == NF_DEBUG_PACKET_TYPE_IFS)
				ifs_parsing(data);
			else if(data->type == NF_DEBUG_PACKET_TYPE_MEMINFO)
				meminfo_parsing(data);
			else
				logmsg_parsing(data);
				
			g_message("%s called q_data free", __FUNCTION__);
			g_free(qdata);
		}
	}
} 

void logmsg_parsing(NF_DEBUG_PACKET *data)
{
	gchar query[DEBUG_SERVER_QUERY_BUFFER]={0,};

	g_message("+++++++++++++++++++++++++++++++++++++++++++++++++++++++");	
#ifdef NF_DEBUG_SERVER
	g_message("%s called", __FUNCTION__);
#endif

#if 1
	sprintf(query, "INSERT INTO logmsg"
		   			"(ipaddr, timeval, msg_type, msg_seq, msg_tag)"
					"VALUES (%d,  CURRENT_TIMESTAMP, %d, 'NULL', '%s');", 
					data->ipaddr, data->type, data->tag);
#else	
	sprintf(query, "INSERT INTO logmsg"
		   			"(ipaddr, timeval, msg_type, msg_seq, msg_tag, msg_text )"
					"VALUES (%d,  CURRENT_TIMESTAMP, %d, 'NULL', '%s', '%s');", 
					data->ipaddr, data->type, data->tag, data->data);
#endif

#ifdef NF_DEBUG_SERVER
	g_message("query:\n%s", query);	
#endif	
	insert_query(query);
}

void meminfo_parsing(NF_DEBUG_PACKET *data)
{
	guint meminfo_offs[] = {1, 4, 7, 10, 13, 16, 19, 22, 25, 28, 31, 34, 37, 40, 43, 46, 49, 52, 55, 58,61, 64, 67};
	gint count=0,i=0;
	gchar seps[] =" :\n";
	gchar *tok=NULL;
	gchar *tok_data[DEBUG_SERVER_MEMINFO_BUF_MAX];
	gchar query[DEBUG_SERVER_QUERY_BUFFER]={0,};
	gchar *temp=NULL;
	gint memtotal, memfree, buffers, cached, swapcached, active, inactive, hightotal, highfree, lowtotal,
			lowfree, swaptotal, swapfree, dirty, writeback, mapped, slab, commitlimit, committed_as, pagetables,
			vmalloctotal, vmallocused, vmallocchunk;

	temp=(char*)malloc(data->size);
	memcpy(temp, data->data, data->size);

	string_parser(temp, seps, tok_data, &count, data->type);
	free(temp);
#ifdef NF_DEBUG_SERVER
	g_message("%s called", __FUNCTION__);
	for(i=0; i<count; i++)
		g_print("tok_data[%d] -> %s\n", i, tok_data[i]);
#endif

	memtotal = strtoul(tok_data[meminfo_offs[0]], NULL, 0);
	memfree = strtoul(tok_data[meminfo_offs[1]], NULL, 0);
	buffers = strtoul(tok_data[meminfo_offs[2]], NULL, 0);
	cached = strtoul(tok_data[meminfo_offs[3]], NULL, 0);
	swapcached = strtoul(tok_data[meminfo_offs[4]], NULL, 0);
	active = strtoul(tok_data[meminfo_offs[5]], NULL, 0);
	inactive = strtoul(tok_data[meminfo_offs[6]], NULL, 0);
	hightotal = strtoul(tok_data[meminfo_offs[7]], NULL, 0);
	highfree = strtoul(tok_data[meminfo_offs[8]], NULL, 0);
	lowtotal = strtoul(tok_data[meminfo_offs[9]], NULL, 0);
	lowfree = strtoul(tok_data[meminfo_offs[10]], NULL, 0);
	swaptotal = strtoul(tok_data[meminfo_offs[11]], NULL, 0);
	swapfree = strtoul(tok_data[meminfo_offs[12]], NULL, 0);
	dirty = strtoul(tok_data[meminfo_offs[13]], NULL, 0);
	writeback = strtoul(tok_data[meminfo_offs[14]], NULL, 0);
	mapped = strtoul(tok_data[meminfo_offs[15]], NULL, 0);
	slab = strtoul(tok_data[meminfo_offs[16]], NULL, 0);
	commitlimit = strtoul(tok_data[meminfo_offs[17]], NULL, 0);
	committed_as = strtoul(tok_data[meminfo_offs[18]], NULL, 0);
	pagetables = strtoul(tok_data[meminfo_offs[19]], NULL, 0);
	vmalloctotal = strtoul(tok_data[meminfo_offs[20]], NULL, 0);
	vmallocused = strtoul(tok_data[meminfo_offs[21]], NULL, 0);
	vmallocchunk = strtoul(tok_data[meminfo_offs[22]], NULL, 0);

#if 1
	sprintf(query, "INSERT INTO meminfo"
		   			"(ipaddr, timeval,  msg_type , msg_seq , msg_tag, memtotal, memfree,"
	 				"buffers, cached, swapcached, active, inactive, hightotal, highfree, lowtotal,"
					"lowfree, swaptotal, swapfree, dirty, writeback, mapped, slab, commitlimit,"
					"committed_as, pagetables, vmalloctotal, vmallocused, vmallocchunk)"
					"VALUES (%d, CURRENT_TIMESTAMP , %d, NULL, '%s',  %d, %d, %d, %d, %d, %d, %d, %d,"
					"%d, %d, %d, %d, %d,%d, %d, %d, %d, %d, %d, %d, %d, %d, %d);",
					data->ipaddr, data->type, data->tag, memtotal, memfree, buffers, cached,
					swapcached,active, inactive, hightotal, highfree, lowtotal, lowfree, swaptotal, swapfree,
					dirty, writeback, mapped, slab, commitlimit, committed_as, pagetables, vmalloctotal,
					vmallocused, vmallocchunk);
#else
	sprintf(query, "INSERT INTO meminfo"
		   			"(ipaddr, timeval,  msg_type , msg_seq , msg_tag, msg_text, memtotal, memfree,"
	 				"buffers, cached, swapcached, active, inactive, hightotal, highfree, lowtotal,"
					"lowfree, swaptotal, swapfree, dirty, writeback, mapped, slab, commitlimit,"
					"committed_as, pagetables, vmalloctotal, vmallocused, vmallocchunk)"
					"VALUES (%d, CURRENT_TIMESTAMP , %d, NULL, '%s', '%s', %d, %d, %d, %d, %d, %d, %d, %d,"
					"%d, %d, %d, %d, %d,%d, %d, %d, %d, %d, %d, %d, %d, %d, %d);",
					data->ipaddr, data->type, data->tag, data->data, memtotal, memfree, buffers, cached,
					swapcached,active, inactive, hightotal, highfree, lowtotal, lowfree, swaptotal, swapfree,
					dirty, writeback, mapped, slab, commitlimit, committed_as, pagetables, vmalloctotal,
					vmallocused, vmallocchunk);
#endif	
#ifdef NF_DEBUG_SERVER
	g_message("query:\n%s", query);
#endif

	memory_free(count, tok_data);
	
	insert_query(query);
}

void ifs_parsing(NF_DEBUG_PACKET *data)
{
	g_message("%s called", __FUNCTION__);

}
void memory_free(gint count, gchar** data)
{
	gint i;

	g_message("%s called", __FUNCTION__);
	for(i=0; i<count; i++)
		free(data[i]);
}

void string_parser(gchar* temp, gchar* seps, gchar** tok_data, gint* cnt, gint type)
{
	gchar *tok=NULL;
	gint i=0;
	gint max_buf_cnt =0;

	if(type == NF_DEBUG_PACKET_TYPE_CMEM)
		max_buf_cnt = DEBUG_SERVER_CMEM_BUF_MAX;
	else if(type == NF_DEBUG_PACKET_TYPE_IFS)
		max_buf_cnt = 0;
	else if(type == NF_DEBUG_PACKET_TYPE_MEMINFO)
		max_buf_cnt = DEBUG_SERVER_MEMINFO_BUF_MAX;	
	else if(type == NF_DEBUG_PACKET_TYPE_LOGMSG)
		max_buf_cnt = 0;
	else
		;

	tok=strtok(temp, seps);
	tok_data[i]=(gchar*)malloc(strlen(tok)+1);
	strcpy(tok_data[i], tok);
	i++;
	
	if(tok != NULL)
	{
		while(1)
		{
			tok = strtok(NULL, seps);
			if(tok == NULL)
				break;
			tok_data[i]=(gchar*)malloc(strlen(tok)+1);
			strcpy(tok_data[i], tok);
			i++;
			if(i >= max_buf_cnt)
			{
				g_warning("%s buffer is not enough.. Buffer Count [%d]", __FUNCTION__,i);
				return;
			}
		}
	}
	*cnt=i;
	return;
}

void cmem_parsing(NF_DEBUG_PACKET *data)
{
//	guint NF_DEBUG_SERVER_CMEM_OFFS[] = {3, 7, 9, 14, 16, 19};
	guint NF_DEBUG_SERVER_CMEM_OFFS[] = {3, 8, 11, 16, 19, 23};
	gint count=0,j=0;
	gchar seps[] =" ,KB%(),-:\n^";
	gchar *tok_data[DEBUG_SERVER_CMEM_BUF_MAX];
	gint size, alloc_cnt, used, fragments, s_free, l_free;
	gchar query[DEBUG_SERVER_QUERY_BUFFER]={0,};
	gchar *temp=NULL;

	temp=(gchar*)malloc(data->size);
	memcpy(temp, data->data, data->size);
	
#ifdef NF_DEBUG_SERVER
	g_message("--------------------------------------------------------------------------\n");
	g_message("[%s]\n", temp);
	g_message("--------------------------------------------------------------------------\n");
#endif
	string_parser(temp, seps, tok_data, &count, data->type);
	free(temp);

#ifdef NF_DEBUG_SERVER
	for(j=0;j<count;j++)
		g_print("tok_data[%d] -> %s\n", j, tok_data[j]);
#endif
	
	size = strtoul(tok_data[NF_DEBUG_SERVER_CMEM_OFFS[0]], NULL, 0);
	alloc_cnt = strtoul(tok_data[NF_DEBUG_SERVER_CMEM_OFFS[1]], NULL, 0);
	used = strtoul(tok_data[NF_DEBUG_SERVER_CMEM_OFFS[2]], NULL, 0);
	fragments = strtoul(tok_data[NF_DEBUG_SERVER_CMEM_OFFS[3]], NULL, 0);
	s_free = strtoul(tok_data[NF_DEBUG_SERVER_CMEM_OFFS[4]], NULL, 0);
	l_free = strtoul(tok_data[NF_DEBUG_SERVER_CMEM_OFFS[5]], NULL, 0);

#ifdef NF_DEBUG_SERVER
	g_print("size[%d]\nalloc_cnt[%d]\nused[%d]\nfragments[%d]\ns_free[%d]\nl_free[%d]\n", 
			size, alloc_cnt, used, fragments, s_free, l_free);
	g_print("count [%d]\n", count);
#endif

	sprintf(query, "INSERT INTO cmem "
					" (ipaddr, timeval, msg_type, msg_seq, msg_tag, msg_text, "
					" total, alloc_cnt,fragments, used, largest_free) "
					" VALUES (%d, CURRENT_TIMESTAMP,%d,NULL, '%s', '%s', %d, %d, %d, %d, %d);",
					data->ipaddr, data->type, data->tag, data->data, size, alloc_cnt,
					fragments, used, l_free);
#if 0
	g_message("--------------------------------------------------------------------------\n");
	g_message("[%s]\n", query);
	g_message("--------------------------------------------------------------------------\n");
#endif
#ifdef NF_DEBUG_SERVER
	g_print("query:\n%s\n", query);
#endif
	insert_query(query);

	memory_free(count, tok_data);
}

static gint insert_query(gchar* query)
{
	gint ret=0;
	if((ret = mysql_query(conn, query)) !=0)
		g_warning("%s Insert statement failed!! ret [%d]", __FUNCTION__, ret);

	return ret;
}

static gint connect_to_sql_server()
{
	gchar *opt_host_name = NULL;		/* server host (default=localhost) 	*/
	gchar *opt_user_name = "debug"; 	/* username (default=login name) 	*/
	gchar *opt_password = "debug"; 		/* password (default=none)			*/
	guint opt_port_num = 0; 			/* port number (use built-in value) */
	gchar *opt_socket_name = NULL; 		/* socket name (use built-in value) */
	gchar *opt_db_name = "nf_debug"; 	/* database name (default=none) 	*/
	guint opt_flags = 0; 				/* connection flags (none) 			*/
	
	conn = mysql_init (NULL);
	if(conn == NULL)
	{
		g_warning("%s mysql_init fail!!!", __FUNCTION__);
		return -1;
	}

	/* connect to server */
	if(mysql_real_connect (conn, opt_host_name, opt_user_name, opt_password,
					opt_db_name, opt_port_num, opt_socket_name, opt_flags) == NULL)
	{
		g_warning("%s mysql_real_connect() fail!!!", __FUNCTION__);
		mysql_close(conn);
		return -1;
	}

	return 0;
}


/*
MYSQL *mysql_real_connect(MYSQL *mysql, const char *host, const char *user, const char *passwd, const char *db, unsigned int port, const char *unix_socket, unsigned long client_flag)
*/

gint HexDump(void *p, gint len, gint base)
{
	static gchar line[] =
    	"00000000  xx xx xx xx  xx xx xx xx  "
		"xx xx xx xx  xx xx xx xx  yyyyyyyy yyyyyyyy\n";
	
	static gchar hex[] = "0123456789abcdef";
	gchar *s;
	gint thistime;
	gchar *l;
	gint col;

	fprintf(stderr, "--------------------------------------------------------------------------------\n");    
	//Debug("0         1         2         3         4         5         6         7");
	//Debug("0123456789012345678901234567890123456789012345678901234567890123456789012345678");
	//Debug("xxxxxxxx  xx xx xx xx  xx xx xx xx  xx xx xx xx  xx xx xx xx  ........ ........");

    
	base -= (gint)p;
    
	for (s = p; len; len -= thistime) {
		sprintf(line, "%08x", (guint)(s + base));
		line[8] = ' ';
		thistime = len > 16 ? 16 : len;
        
		l = line + 10;
		for (col = 0; col < thistime; col++) {
			*l++ = hex[(*s & 0xf0) >> 4];
			*l++ = hex[*s++ & 0x0f];
			l += ((col & 3) == 3) + 1;
		}
		
		while (col < 16) {
			*l = l[1] = ' ';
			l += ((col++ & 3) == 3) + 3;
		}
        
		s -= thistime;
		for (col = 0; col < thistime; col++) {
			*l++ = isprint(*s) ? *s : '.';
			l += col == 7;
			s++;
		}
        
		while (col < 16) {
			*l++ = ' ';
			l += col++ == 7;
		}
		fprintf(stderr,"%s",line);
    }
	
	fprintf(stderr,"--------------------------------------------------------------------------------\n") ;    
	
	return 0;
}


