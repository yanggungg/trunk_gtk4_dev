/* $Id: upnpc.c,v 1.75 2011/02/15 11:13:21 nanard Exp $ */
/* Project : miniupnp
 * Author : Thomas Bernard
 * Copyright (c) 2005-2011 Thomas Bernard
 * This software is subject to the conditions detailed in the
 * LICENCE file provided in this distribution. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <net/if.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <time.h>
#ifdef WIN32
#include <winsock2.h>
#define snprintf _snprintf
#endif
#include "miniwget.h"
#include "miniupnpc.h"
#include "upnpcommands.h"
#include "upnperrors.h"

#define ETHERNET_DEV	"eth0"
#define BRIDGE_DEV		"br0"

static int is_open_mode = 0;

char parse_ip_addr[32] = {0,};

char *parse_desc(char *desc)
{
#if 0
	char *start;
	char *stop;
#endif
	static char parse_ip[20];
	int i = 0;
	char *temp_str1;
	char *temp_str2;
	char temp_count[10];
	int  val;
	int check_count = 0;

	memset(parse_ip_addr, 0x00, sizeof(parse_ip_addr));

	
	val = strtol(desc + 7, &temp_str1, 10);
	sprintf(parse_ip_addr,"%d",val);

    while((temp_str1[0] == '.') && (check_count < 3))
    {
		val = strtol(temp_str1+1, &temp_str2, 10);
		memset(temp_count, 0x00, sizeof(temp_count));
		sprintf(temp_count,".%d",val);
		strcat(parse_ip_addr, temp_count);
		temp_str1 = temp_str2;
		check_count++;
    }
    
	if(strlen(parse_ip_addr) > 0)
		printf("ip [%s] count [%d] \n",parse_ip_addr, check_count);

	return parse_ip_addr;

#if 0
	start = desc;
	start+=7;

	stop = strchr(start, ':');

	while(start != stop)
	{
		parse_ip[i++] = *start;
		start++;
	}
	parse_ip[i] = '\0';
	return parse_ip;
#endif
}


/* protofix() checks if protocol is "UDP" or "TCP" 
 * returns NULL if not */

static void 
upnp_change_uint_to_ip(unsigned int *out, unsigned int in)
{
	out[0] = (in >> 24) & 0x000000ff;
	out[1] = (in >> 16) & 0x000000ff;
	out[2] = (in >> 8) & 0x000000ff;
	out[3] = in & 0x000000ff;

  printf("out[0][%d] out[1][%d] out[2][%d] out[3][%d] \n",out[0],out[1],out[2],out[3]);
}

static int upnp_get_mac(const char *dev, char *buff)
{
    int   i, sockfd;
    unsigned char *pdata;

    struct ifreq  ifr;

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        return -1;
    }

    strncpy(ifr.ifr_name, dev, IFNAMSIZ);
    ifr.ifr_hwaddr.sa_family = AF_INET;

    if (ioctl(sockfd, SIOCGIFHWADDR, &ifr) < 0) {
    	close(sockfd);
        return -2;
    }

    pdata = (unsigned char*)ifr.ifr_hwaddr.sa_data;

    for (i = 0; i < 6; i++)
    {
        buff[i] = *pdata++;
		printf("buff i[%d]  [0x%x]\n",i,buff[i]);
    }

    close(sockfd);

    return 0;
}



static unsigned int upnp_get_ip(const char *dev)
{
    int   sockfd;
    unsigned long addr = (unsigned long)-1;

    struct ifreq ifr;
    struct sockaddr_in *sap;

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        return ((unsigned long)-1);
    }

    strncpy(ifr.ifr_name, dev, IFNAMSIZ);
    ifr.ifr_name[IFNAMSIZ-1] = '\0';
    ifr.ifr_addr.sa_family = AF_INET;

    if (ioctl(sockfd, SIOCGIFADDR, &ifr) < 0) {
    }
    else {
        sap  = (struct sockaddr_in*)&ifr.ifr_addr;
        addr = *((unsigned long*)&sap->sin_addr);
    }
    close(sockfd);

    return (addr);
}


int  upnp_netif_get_mac( char *ret_mac)
{	
	int ret;	
//	g_return_val_if_fail ( ret_mac , FALSE );
	
	memset( ret_mac, 0x00, 6);
	
	if (is_open_mode) {
		ret = upnp_get_mac(BRIDGE_DEV, ret_mac);
	} else {
		ret = upnp_get_mac(ETHERNET_DEV, ret_mac);
	}
	printf("ret = %d\n",ret);
	
	return (ret == 0) ? 1 : 0;
}



const char * protofix(const char * proto)
{
	static const char proto_tcp[4] = { 'T', 'C', 'P', 0};
	static const char proto_udp[4] = { 'U', 'D', 'P', 0};
	int i, b;
	for(i=0, b=1; i<4; i++)
		b = b && (   (proto[i] == proto_tcp[i]) 
		          || (proto[i] == (proto_tcp[i] | 32)) );
	if(b)
		return proto_tcp;
	for(i=0, b=1; i<4; i++)
		b = b && (   (proto[i] == proto_udp[i])
		          || (proto[i] == (proto_udp[i] | 32)) );
	if(b)
		return proto_udp;
	return 0;
}

static void DisplayInfos(struct UPNPUrls * urls,
                         struct IGDdatas * data)
{
	char externalIPAddress[16];
	char connectionType[64];
	char status[64];
	char lastconnerr[64];
	unsigned int uptime;
	unsigned int brUp, brDown;
	time_t timenow, timestarted;
	int r;
	UPNP_GetConnectionTypeInfo(urls->controlURL,
	                           data->first.servicetype,
							   connectionType);
	if(connectionType[0])
		printf("Connection Type : %s\n", connectionType);
	else
		printf("GetConnectionTypeInfo failed.\n");
	UPNP_GetStatusInfo(urls->controlURL, data->first.servicetype,
	                   status, &uptime, lastconnerr);
	printf("Status : %s, uptime=%us, LastConnectionError : %s\n",
	       status, uptime, lastconnerr);
	timenow = time(NULL);
	timestarted = timenow - uptime;
	printf("  Time started : %s", ctime(&timestarted));
	UPNP_GetLinkLayerMaxBitRates(urls->controlURL_CIF, data->CIF.servicetype,
			&brDown, &brUp);
	printf("MaxBitRateDown : %u bps   MaxBitRateUp %u bps\n", brDown, brUp);
	r = UPNP_GetExternalIPAddress(urls->controlURL,
	                          data->first.servicetype,
							  externalIPAddress);


	if(r != UPNPCOMMAND_SUCCESS)
		printf("GetExternalIPAddress() returned %d\n", r);
	if(externalIPAddress[0])
		printf("ExternalIPAddress = %s\n", externalIPAddress);
	else
		printf("GetExternalIPAddress failed.\n");
}


static int nf_extIP_displayInfos(struct UPNPUrls * urls,
                         struct IGDdatas * data, char *ex_ip)
{
	char externalIPAddress[16];
	char connectionType[64];
	char status[64];
	char lastconnerr[64];
	unsigned int uptime;
	unsigned int brUp, brDown;
	time_t timenow, timestarted;
	int r;
	UPNP_GetConnectionTypeInfo(urls->controlURL,
	                           data->first.servicetype,
							   connectionType);
	if(connectionType[0])
		printf("Connection Type : %s\n", connectionType);
	else
		printf("GetConnectionTypeInfo failed.\n");
	UPNP_GetStatusInfo(urls->controlURL, data->first.servicetype,
	                   status, &uptime, lastconnerr);
	printf("Status : %s, uptime=%us, LastConnectionError : %s\n",
	       status, uptime, lastconnerr);
	timenow = time(NULL);
	timestarted = timenow - uptime;
	printf("  Time started : %s", ctime(&timestarted));
	UPNP_GetLinkLayerMaxBitRates(urls->controlURL_CIF, data->CIF.servicetype,
			&brDown, &brUp);
	printf("MaxBitRateDown : %u bps   MaxBitRateUp %u bps\n", brDown, brUp);
	r = UPNP_GetExternalIPAddress(urls->controlURL,
	                          data->first.servicetype,
							  externalIPAddress);


	if(r != UPNPCOMMAND_SUCCESS)
		printf("GetExternalIPAddress() returned %d\n", r);

	
	if(externalIPAddress[0])
	{
	//	printf("ExternalIPAddress = %s\n", externalIPAddress);
		strncpy(ex_ip, externalIPAddress, 16); //externalIPAddress len
		return r;
	}
	else
	{
		printf("GetExternalIPAddress failed.\n");
		return -5;
	}
}

static void GetConnectionStatus(struct UPNPUrls * urls,
                               struct IGDdatas * data)
{
	unsigned int bytessent, bytesreceived, packetsreceived, packetssent;
	DisplayInfos(urls, data);
	bytessent = UPNP_GetTotalBytesSent(urls->controlURL_CIF, data->CIF.servicetype);
	bytesreceived = UPNP_GetTotalBytesReceived(urls->controlURL_CIF, data->CIF.servicetype);
	packetssent = UPNP_GetTotalPacketsSent(urls->controlURL_CIF, data->CIF.servicetype);
	packetsreceived = UPNP_GetTotalPacketsReceived(urls->controlURL_CIF, data->CIF.servicetype);
	printf("Bytes:   Sent: %8u\tRecv: %8u\n", bytessent, bytesreceived);
	printf("Packets: Sent: %8u\tRecv: %8u\n", packetssent, packetsreceived);
}


#if 0
static void ListRedirections(struct UPNPUrls * urls,
                             struct IGDdatas * data)
{
	int r;
	int i = 0;
	char index[6];
	char intClient[16];
	char intPort[6];
	char extPort[6];
	char protocol[4];
	char desc[80];
	char enabled[6];
	char rHost[64];
	char duration[16];
	/*unsigned int num=0;
	UPNP_GetPortMappingNumberOfEntries(urls->controlURL, data->servicetype, &num);
	printf("PortMappingNumberOfEntries : %u\n", num);*/
	do {
		snprintf(index, 6, "%d", i);
		rHost[0] = '\0'; enabled[0] = '\0';
		duration[0] = '\0'; desc[0] = '\0';
		extPort[0] = '\0'; intPort[0] = '\0'; intClient[0] = '\0';
		r = UPNP_GetGenericPortMappingEntry(urls->controlURL,
		                               data->first.servicetype,
		                               index,
		                               extPort, intClient, intPort,
									   protocol, desc, enabled,
									   rHost, duration);
		if(r==0)
		/*
			printf("%02d - %s %s->%s:%s\tenabled=%s leaseDuration=%s\n"
			       "     desc='%s' rHost='%s'\n",
			       i, protocol, extPort, intClient, intPort,
				   enabled, duration,
				   desc, rHost);
				   */
			printf("%2d %s %5s->%s:%-5s '%s' '%s'\n",
			       i, protocol, extPort, intClient, intPort,
			       desc, rHost);
		else
			printf("GetGenericPortMappingEntry() returned %d (%s)\n",
			       r, strupnperror(r));
		i++;
	} while(r==0);
}

#else
static void ListRedirections(struct UPNPUrls * urls,
                             struct IGDdatas * data, char *mapping_port, struct UPNP_PORT_CHECK *check_port)
{
	int r;
	int i = 0;
	char index[6];
	char intClient[16];
	char intPort[6];
	char extPort[6];
	char protocol[4];
	char desc[80];
	char enabled[6];
	char rHost[64];
	char duration[16];
	/*unsigned int num=0;
	UPNP_GetPortMappingNumberOfEntries(urls->controlURL, data->servicetype, &num);
	printf("PortMappingNumberOfEntries : %u\n", num);*/

	printf("itx auto port list get... gogogogoogo  \n");
	do {
		snprintf(index, 6, "%d", i);
		rHost[0] = '\0'; enabled[0] = '\0';
		duration[0] = '\0'; desc[0] = '\0';
		extPort[0] = '\0'; intPort[0] = '\0'; intClient[0] = '\0';
		r = UPNP_GetGenericPortMappingEntry(urls->controlURL, data->first.servicetype,
		                               index,
		                               extPort, intClient, intPort,
									   protocol, desc, enabled,
									   rHost, duration);
		if(r==0)
    {  
		/*
			printf("%02d - %s %s->%s:%s\tenabled=%s leaseDuration=%s\n"
			       "     desc='%s' rHost='%s'\n",
			       i, protocol, extPort, intClient, intPort,
				   enabled, duration,
				   desc, rHost);
				   */
	//		printf("%2d %s %5s->%s:%-5s '%s' \n",
	//		       i, protocol, extPort, intClient, intPort, desc);

//	printf("UPNP PortMap i:%d -> %s, %s, %s, %s, %s, %s, %s, %s\n", i, rHost, extPort, protocol, intClient, intPort, enabled, desc, duration);

		if(!strcmp(extPort, mapping_port))
		{
			check_port->equal_set = EQUAL_PORT;

			if(strlen(check_port->Description) != 0)
			{
				if(!strcmp(desc, check_port->Description))
				{
					check_port->equal_set = EQUAL_PORT_DESC;

					if(strlen(check_port->ip) != 0)
					{
						if(!strcmp( intClient, check_port->ip))
						{
							check_port->equal_set = EQUAL_PORT_DESC_IP;
						}
					}
				}
			}
		}
		else
		{
			if(strlen(check_port->Description) != 0)
			{
				if(!strcmp(desc, check_port->Description))
				{
					check_port->prev_set = 1;
					strncpy(check_port->port, extPort, sizeof(extPort));				
				}
			}
		}
/*							
      if(!strcmp(extPort, mapping_port))  // ���� ��Ʈ �ճ� ã��. asm
      {
        check_port->is_same_port = 1;

        if(strlen(check_port->Description) != 0)  // ������ ��ϵ� ���� �ճ� ã��. asm 
        {
          if(!strcmp(desc, check_port->Description))
          {
			if(!strcmp( intClient, check_port->ip))
	            check_port->is_same_set = 1;
          }
        }
      }

      if(strlen(check_port->Description) != 0)  // ������ ��ϵ� ���� �ճ� ã��. asm 
      {
        if(!strcmp(desc, check_port->Description))
        {
          check_port->is_same_desc = 1;
          strncpy(check_port->port, extPort, sizeof(extPort));
        }
      }
*/
    }
		else
			printf("GetGenericPortMappingEntry() returned %d (%s)\n",
			       r, strupnperror(r));
		i++;
	} while(r==0);

}


static void del_ListRedirections(struct UPNPUrls * urls,
                             struct IGDdatas * data, char *mapping_port, struct UPNP_PORT_CHECK *check_port)
{
	int r;
	int i = 0;
	char index[6];
	char intClient[16];
	char intPort[6];
	char extPort[6];
	char protocol[4];
	char desc[80];
	char enabled[6];
	char rHost[64];
	char duration[16];
	/*unsigned int num=0;
	UPNP_GetPortMappingNumberOfEntries(urls->controlURL, data->first.servicetype, &num);
	printf("PortMappingNumberOfEntries : %u\n", num);*/
	
	printf("itx port delete...... gogogogogo \n");
	do {
		snprintf(index, 6, "%d", i);
		rHost[0] = '\0'; enabled[0] = '\0';
		duration[0] = '\0'; desc[0] = '\0';
		extPort[0] = '\0'; intPort[0] = '\0'; intClient[0] = '\0';
		r = UPNP_GetGenericPortMappingEntry(urls->controlURL, data->first.servicetype,
		                               index,
		                               extPort, intClient, intPort,
									   protocol, desc, enabled,
									   rHost, duration);
		if(r==0)
    {  
		/*
			printf("%02d - %s %s->%s:%s\tenabled=%s leaseDuration=%s\n"
			       "     desc='%s' rHost='%s'\n",
			       i, protocol, extPort, intClient, intPort,
				   enabled, duration,
				   desc, rHost);
				   */
/*		
			printf("%2d %s %5s->%s:%-5s '%s' \n",
			       i, protocol, extPort, intClient, intPort, desc);
*/

		if(!strcmp(extPort, mapping_port))  // ���� ��Ʈ �ճ� ã��. asm
		{
			if(strlen(check_port->Description) != 0)  // ������ ��ϵ� ���� �ճ� ã��. asm 
			{
				if(!strcmp(desc, check_port->Description))
				{
					check_port->prev_set = 1;
				}
			}
		}

/*		
      if(!strcmp(extPort, mapping_port))  // ���� ��Ʈ �ճ� ã��. asm
      {
        if(strlen(check_port->Description) != 0)  // ������ ��ϵ� ���� �ճ� ã��. asm 
        {
          if(!strcmp(desc, check_port->Description))
          {
            check_port->is_same_port = 1;
          }
        }
      }
*/   
    }
		else
			printf("GetGenericPortMappingEntry() returned %d (%s)\n",
			       r, strupnperror(r));
		i++;
	} while(r==0);

}

#endif
static void NewListRedirections(struct UPNPUrls * urls,
                                struct IGDdatas * data)
{
	int r;
	int i = 0;
	struct PortMappingParserData pdata;
	struct PortMapping * pm;

	memset(&pdata, 0, sizeof(struct PortMappingParserData));
	r = UPNP_GetListOfPortMappings(urls->controlURL,
                                   data->first.servicetype,
	                               "0",
	                               "65535",
	                               "TCP",
	                               "1000",
	                               &pdata);
	if(r == UPNPCOMMAND_SUCCESS)
	{
		for(pm = pdata.head.lh_first; pm != NULL; pm = pm->entries.le_next)
		{
			printf("%2d %s %5hu->%s:%-5hu '%s' '%s'\n",
			       i, pm->protocol, pm->externalPort, pm->internalClient,
			       pm->internalPort,
			       pm->description, pm->remoteHost);
			i++;
		}
		FreePortListing(&pdata);
	}
	else
	{
		printf("GetListOfPortMappings() returned %d (%s)\n",
		       r, strupnperror(r));
	}
	r = UPNP_GetListOfPortMappings(urls->controlURL,
                                   data->first.servicetype,
	                               "0",
	                               "65535",
	                               "UDP",
	                               "1000",
	                               &pdata);
	if(r == UPNPCOMMAND_SUCCESS)
	{
		for(pm = pdata.head.lh_first; pm != NULL; pm = pm->entries.le_next)
		{
			printf("%2d %s %5hu->%s:%-5hu '%s' '%s'\n",
			       i, pm->protocol, pm->externalPort, pm->internalClient,
			       pm->internalPort,
			       pm->description, pm->remoteHost);
			i++;
		}
		FreePortListing(&pdata);
	}
	else
	{
		printf("GetListOfPortMappings() returned %d (%s)\n",
		       r, strupnperror(r));
	}
}

/* Test function 
 * 1 - get connection type
 * 2 - get extenal ip address
 * 3 - Add port mapping
 * 4 - get this port mapping from the IGD */
static int SetRedirectAndTest(struct UPNPUrls * urls,
                               struct IGDdatas * data,
							   const char * iaddr,
							   const char * iport,
							   const char * eport,
                               const char * proto,
                 const char * desc_info, const char * conn_addr,
                               const char * leaseDuration)
{
	char externalIPAddress[16];
	char intClient[16];
	char intPort[6];
	int r;
	int ret_t = 0;

	printf("SetRedirectAndTest start ===>> \n");

	if(!iaddr || !iport || !eport || !proto)
	{
		fprintf(stderr, "Wrong arguments\n");
		return 100;
	}
	proto = protofix(proto);
	if(!proto)
	{
		fprintf(stderr, "invalid protocol\n");
		return 100;
	}
	
	UPNP_GetExternalIPAddress(urls->controlURL,
	                          data->first.servicetype,
							  externalIPAddress);
	if(externalIPAddress[0])
		printf("ExternalIPAddress = %s\n", externalIPAddress);
	else
		printf("GetExternalIPAddress failed.\n");
	
	r = UPNP_AddPortMapping(urls->controlURL, data->first.servicetype,
	                        eport, iport, iaddr, desc_info, proto, 0, leaseDuration);
	if(r!=UPNPCOMMAND_SUCCESS)
	{
		printf("AddPortMapping(%s, %s, %s) failed with code %d (%s)\n",
		       eport, iport, iaddr, r, strupnperror(r));
		return 100;
	}

	r = UPNP_GetSpecificPortMappingEntry(urls->controlURL,
	                                 data->first.servicetype,
    	                             eport, proto,
									 intClient, intPort);
	if(r!=UPNPCOMMAND_SUCCESS)
	{
		printf("GetSpecificPortMappingEntry() failed with code %d (%s)\n",
		       r, strupnperror(r));
		ret_t = 100;
	}
	if(intClient[0]) {
		printf("InternalIP:Port = %s:%s\n", intClient, intPort);
		printf("external %s:%s %s is redirected to internal %s:%s\n",
		       externalIPAddress, eport, proto, intClient, intPort);
    sprintf(conn_addr,"%s",externalIPAddress);
	}
	return ret_t;
}

static int
RemoveRedirect(struct UPNPUrls * urls,
               struct IGDdatas * data,
			   const char * eport,
			   const char * proto)
{
	int r;

	printf("RemoveRedirect start ===>> \n");

	
	if(!proto || !eport)
	{
		fprintf(stderr, "invalid arguments\n");
		return;
	}
	proto = protofix(proto);
	if(!proto)
	{
		fprintf(stderr, "protocol invalid\n");
		return;
	}
	r = UPNP_DeletePortMapping(urls->controlURL, data->first.servicetype, eport, proto, 0);
	printf("UPNP_DeletePortMapping() returned : %d\n", r);
  return r;
}


/* sample upnp client program */
#if 0
int main(int argc, char ** argv)
{
	char command = 0;
	char ** commandargv = 0;
	int commandargc = 0;
	struct UPNPDev * devlist = 0;
	char lanaddr[64];	/* my ip address on the LAN */
	int i;
	const char * rootdescurl = 0;
	const char * multicastif = 0;
	const char * minissdpdpath = 0;
	int retcode = 0;

#ifdef WIN32
	WSADATA wsaData;
	int nResult = WSAStartup(MAKEWORD(2,2), &wsaData);
	if(nResult != NO_ERROR)
	{
		fprintf(stderr, "WSAStartup() failed.\n");
		return -1;
	}
#endif
    printf("upnpc : miniupnpc library test client. (c) 2006-2011 Thomas Bernard\n");
    printf("Go to http://miniupnp.free.fr/ or http://miniupnp.tuxfamily.org/\n"
	       "for more information.\n");
	/* command line processing */
	for(i=1; i<argc; i++)
	{
		if(argv[i][0] == '-')
		{
			if(argv[i][1] == 'u')
				rootdescurl = argv[++i];
			else if(argv[i][1] == 'm')
				multicastif = argv[++i];
			else if(argv[i][1] == 'p')
				minissdpdpath = argv[++i];
			else
			{
				command = argv[i][1];
				i++;
				commandargv = argv + i;
				commandargc = argc - i;
				break;
			}
		}
		else
		{
			fprintf(stderr, "option '%s' invalid\n", argv[i]);
		}
	}

	if(!command || (command == 'a' && commandargc<4)
	   || (command == 'd' && argc<2)
	   || (command == 'r' && argc<2))
	{
		fprintf(stderr, "Usage :\t%s [options] -a ip port external_port protocol\n\t\tAdd port redirection\n", argv[0]);
		fprintf(stderr, "       \t%s [options] -d external_port protocol [port2 protocol2] [...]\n\t\tDelete port redirection\n", argv[0]);
		fprintf(stderr, "       \t%s [options] -s\n\t\tGet Connection status\n", argv[0]);
		fprintf(stderr, "       \t%s [options] -l\n\t\tList redirections\n", argv[0]);
		fprintf(stderr, "       \t%s [options] -L\n\t\tList redirections (using GetListOfPortMappings)\n", argv[0]);
		fprintf(stderr, "       \t%s [options] -r port1 protocol1 [port2 protocol2] [...]\n\t\tAdd all redirections to the current host\n", argv[0]);
		fprintf(stderr, "\nprotocol is UDP or TCP\n");
		fprintf(stderr, "Options:\n");
		fprintf(stderr, "  -u url : bypass discovery process by providing the XML root description url.\n");
		fprintf(stderr, "  -m address : provide ip address of the interface to use for sending SSDP multicast packets.\n");
		fprintf(stderr, "  -p path : use this path for MiniSSDPd socket.\n");
		return 1;
	}

	if( rootdescurl
	  || (devlist = upnpDiscover(2000, multicastif, minissdpdpath, 0)))
	{
		struct UPNPDev * device;
		struct UPNPUrls urls;
		struct IGDdatas data;
		if(devlist)
		{
			printf("List of UPNP devices found on the network :\n");
			for(device = devlist; device; device = device->pNext)
			{
				printf(" desc: %s\n st: %s\n\n",
					   device->descURL, device->st);
			}
		}
		i = 1;
		if( (rootdescurl && UPNP_GetIGDFromUrl(rootdescurl, &urls, &data, lanaddr, sizeof(lanaddr)))
		  || (i = UPNP_GetValidIGD(devlist, &urls, &data, lanaddr, sizeof(lanaddr))))
		{
			switch(i) {
			case 1:
				printf("Found valid IGD : %s\n", urls.controlURL);
				break;
			case 2:
				printf("Found a (not connected?) IGD : %s\n", urls.controlURL);
				printf("Trying to continue anyway\n");
				break;
			case 3:
				printf("UPnP device found. Is it an IGD ? : %s\n", urls.controlURL);
				printf("Trying to continue anyway\n");
				break;
			default:
				printf("Found device (igd ?) : %s\n", urls.controlURL);
				printf("Trying to continue anyway\n");
			}
			printf("Local LAN ip address : %s\n", lanaddr);
			#if 0
			printf("getting \"%s\"\n", urls.ipcondescURL);
			descXML = miniwget(urls.ipcondescURL, &descXMLsize);
			if(descXML)
			{
				/*fwrite(descXML, 1, descXMLsize, stdout);*/
				free(descXML); descXML = NULL;
			}
			#endif

			switch(command)
			{
			case 'l':
				DisplayInfos(&urls, &data);
				ListRedirections(&urls, &data);
				break;
			case 'L':
				NewListRedirections(&urls, &data);
				break;
			case 'a':
				SetRedirectAndTest(&urls, &data,
				                   commandargv[0], commandargv[1],
				                   commandargv[2], commandargv[3], "0");
				break;
			case 'd':
				for(i=0; i<commandargc; i+=2)
				{
					RemoveRedirect(&urls, &data, commandargv[i], commandargv[i+1]);
				}
				break;
			case 's':
				GetConnectionStatus(&urls, &data);
				break;
			case 'r':
				for(i=0; i<commandargc; i+=2)
				{
					/*printf("port %s protocol %s\n", argv[i], argv[i+1]);*/
					SetRedirectAndTest(&urls, &data,
					                   lanaddr, commandargv[i],
									   commandargv[i], commandargv[i+1], "0");
				}
				break;
			default:
				fprintf(stderr, "Unknown switch -%c\n", command);
				retcode = 1;
			}

			FreeUPNPUrls(&urls);
		}
		else
		{
			fprintf(stderr, "No valid UPNP Internet Gateway Device found.\n");
			retcode = 1;
		}
		freeUPNPDevlist(devlist); devlist = 0;
	}
	else
	{
		fprintf(stderr, "No IGD UPnP Device found on the network !\n");
		retcode = 1;
	}
	return retcode;
}
#endif

#if 1
int nf_upnp_port_forwording(int int_port, int desc_type, char *conn_addr)
{
	int is_same_port, ret, remove_ret = 0;
	struct UPNPDev * devlist = 0;
	char lanaddr[64];	/* my ip address on the LAN */
	char port[6] = {0,};
	char ext_port[6] = {0,};
	char ip[16] = {0,};
	unsigned int temp_ip[4];

	unsigned char mac_addr[6] = {0,};
	unsigned char desc_info[80] = {0,};

	int i;
	int test_ret = 0;
	unsigned int cur_ip;
	const char * rootdescurl = 0;
	const char * multicastif = 0;
	const char * minissdpdpath = 0;
	char *desc_ip;

#ifdef WIN32
	WSADATA wsaData;
	int nResult = WSAStartup(MAKEWORD(2,2), &wsaData);
	if(nResult != NO_ERROR)
	{
		fprintf(stderr, "WSAStartup() failed.\n");
		return -1;
	}
#endif
	//    printf("upnpc : miniupnpc library test client. (c) 2006-2008 Thomas Bernard\n");
	//    printf("Go to http://miniupnp.free.fr/ or http://miniupnp.tuxfamily.org/\n"
	//	       "for more information.\n");
	/* command line processing */
#if 0 //asm test
	for(i=1; i<argc; i++)
	{
		if(argv[i][0] == '-')
		{
			if(argv[i][1] == 'u')
				rootdescurl = argv[++i];
			else if(argv[i][1] == 'm')
				multicastif = argv[++i];
			else if(argv[i][1] == 'p')
				minissdpdpath = argv[++i];
			else
			{
				command = argv[i][1];
				i++;
				commandargv = argv + i;
				commandargc = argc - i;
				break;
			}
		}
		else
		{
			fprintf(stderr, "option '%s' invalid\n", argv[i]);
		}
	}
	if(!command || (command == 'a' && commandargc<4)
			|| (command == 'd' && argc<2)
			|| (command == 'r' && argc<2))
	{
		fprintf(stderr, "Usage :\t%s [options] -a ip port external_port protocol\n\t\tAdd port redirection\n", argv[0]);
		fprintf(stderr, "       \t%s [options] -d external_port protocol\n\t\tDelete port redirection\n", argv[0]);
		fprintf(stderr, "       \t%s [options] -s\n\t\tGet Connection status\n", argv[0]);
		fprintf(stderr, "       \t%s [options] -l\n\t\tList redirections\n", argv[0]);
		fprintf(stderr, "       \t%s [options] -r port1 protocol1 [port2 protocol2] [...]\n\t\tAdd all redirections to the current host\n", argv[0]);
		fprintf(stderr, "\nprotocol is UDP or TCP\n");
		fprintf(stderr, "Options:\n");
		fprintf(stderr, "  -u url : bypass discovery process by providing the XML root description url.\n");
		fprintf(stderr, "  -m address : provide ip address of the interface to use for sending SSDP multicast packets.\n");
		fprintf(stderr, "  -p path : use this path for MiniSSDPd socket.\n");
		return 1;
	}
#endif

	devlist = upnpDiscover(2000, multicastif, minissdpdpath, 0);

	if(devlist != NULL)  // devlist ã�� �۾�.
	{
		struct UPNPDev * device;
		struct UPNPUrls urls;
		struct IGDdatas data;
		struct UPNP_PORT_CHECK itx_port_check;
		char tmp_ip[128] = {0,};

		memset(&itx_port_check, 0x00, sizeof(struct UPNP_PORT_CHECK));


		if(devlist)
		{
			for(device = devlist; device; device = device->pNext)
			{
			  if(strlen(device->descURL) > 0)
        {   
          printf("List of UPNP devices found on the network : descURL [%s]\n",device->descURL);

  			  if(strlen(device->descURL) < 128)
    				strcpy(tmp_ip, device->descURL);
          else
            strncpy(tmp_ip, device->descURL, 127);
          
  				printf(" desc: %s\n st: %s\n\n",
  						device->descURL, device->st);
        }
			}
		}

		i = 1;

		printf("list print end :  ...IGD valid check...~~~~ \n");

		//    i = UPNP_GetValidIGD(devlist, &urls, &data, lanaddr, sizeof(lanaddr));


		sprintf(port,"%d",int_port);
		sprintf(ext_port,"%d",int_port);
		//   itoa(int_port, test_port, 10);
		if (is_open_mode) {
			cur_ip = ntohl(upnp_get_ip(BRIDGE_DEV));
		} else {
			cur_ip = ntohl(upnp_get_ip(ETHERNET_DEV));
		}

		printf("0x%x\n",cur_ip);
		upnp_change_uint_to_ip(temp_ip, cur_ip);
		sprintf(ip,"%d.%d.%d.%d",temp_ip[0],temp_ip[1],temp_ip[2],temp_ip[3]);
		upnp_netif_get_mac(mac_addr);




	
		////////////////////////////////////////////////////////////
		// asm : SET ���� IP�� ������ IP �� ���ڸ� 3�� (xxx.xxx.xxx.000) �� 
		// ���Ͽ� ã�� �����Ⱑ ��Ʈ�� ���� �մ� �����Ⱑ �´��� �˾� ����.
		desc_ip = parse_desc(tmp_ip);
		if(!strcmp(ip , desc_ip)) {
			printf("UpNp is not supported Router\n");
			printf("ip[%s]\n",ip);
			freeUPNPDevlist(devlist);
			return 107;
		}
		////////////////////////////////////////////////////////////

		strncpy(itx_port_check.ip, ip, sizeof(itx_port_check.ip));

		if(desc_type == 0) 
			sprintf(desc_info,"itxrtsp%02x%02x%02x%02x%02x%02x",mac_addr[0],mac_addr[1],mac_addr[2],mac_addr[3],mac_addr[4],mac_addr[5]);
		else if(desc_type == 1)
			sprintf(desc_info,"itxweb%02x%02x%02x%02x%02x%02x",mac_addr[0],mac_addr[1],mac_addr[2],mac_addr[3],mac_addr[4],mac_addr[5]);


//		printf("port[%s] ip[%s]\n 0[%x] 1[%x] 2[%x] 3[%x] 4[%x] 5[%x] \n",port, ip, mac_addr[0],mac_addr[1],mac_addr[2],mac_addr[3],mac_addr[4],mac_addr[5]);


		if( (rootdescurl && UPNP_GetIGDFromUrl(rootdescurl, &urls, &data, lanaddr, sizeof(lanaddr)))
				|| (i = UPNP_GetValidIGD(devlist, &urls, &data, lanaddr, sizeof(lanaddr))))
		{
			printf("\n\nUPNP_GetValidIGD :  i [%d] \n\n",i);
			ret = i + 100;
			switch(i) {
				case 1:
					printf("Found valid IGD : %s\n", urls.controlURL);
					break;
				case 2:
					printf("Found a (not connected?) IGD : %s\n", urls.controlURL);
					printf("Trying to continue anyway\n");
					break;
				case 3:
					printf("UPnP device found. Is it an IGD ? : %s\n", urls.controlURL);
					printf("Trying to continue anyway\n");
					break;
				default:
					printf("Found device (igd ?) : %s\n", urls.controlURL);
					printf("Trying to continue anyway\n");
			}
			printf("Local LAN ip address : %s\n", lanaddr);
#if 0
			printf("getting \"%s\"\n", urls.ipcondescURL);
			descXML = miniwget(urls.ipcondescURL, &descXMLsize);
			if(descXML)
			{
				/*fwrite(descXML, 1, descXMLsize, stdout);*/
				free(descXML); descXML = NULL;
			}
#endif
#if 0
			GetConnectionStatus(&urls, &data);
#else
			DisplayInfos(&urls, &data);
#endif
			if(desc_info != NULL)
			{
				strcpy(itx_port_check.Description ,desc_info);
			}
	//		printf("11 is_same_port[%d] is_same_desc[%d] desc_info[%s] delete_port[%s]\n",itx_port_check.is_same_port, itx_port_check.is_same_desc, desc_info,itx_port_check.port);

			ListRedirections(&urls, &data, port, &itx_port_check);

//			printf(" is_same_port[%d] is_same_desc[%d] \n",itx_port_check.is_same_port, itx_port_check.is_same_desc);

			remove_ret = 0;

			if(itx_port_check.prev_set == 1)
			{
				remove_ret = RemoveRedirect(&urls, &data, itx_port_check.port, "tcp");
			}

			if( remove_ret == 0 )
			{
				if(itx_port_check.equal_set == EQUAL_PORT_DESC_IP)
				{
//					printf("%s - %d\n", __FUNCTION__, __LINE__);
					ret = 101;
				}				
				else if(itx_port_check.equal_set == EQUAL_PORT)
				{
					int remove;					
					remove = RemoveRedirect(&urls, &data, port, "tcp");

					if( remove == 0 )
					{		
						test_ret = SetRedirectAndTest(&urls, &data,	ip, port, ext_port, "tcp", desc_info, conn_addr , "0");
						
						if(test_ret == 100)
						{
//							printf("%s - %d\n", __FUNCTION__, __LINE__);						
							ret = 106;
						}
						else
						{
//							printf("%s - %d\n", __FUNCTION__, __LINE__);						
							ret = 100;
						}
					}
					else
					{
//						printf("%s - %d\n", __FUNCTION__, __LINE__);
						ret = 105;
					}
				}
				else if(itx_port_check.equal_set == EQUAL_PORT_DESC)
				{
					int remove;					
					remove = RemoveRedirect(&urls, &data, port, "tcp");

					if( remove == 0 )
					{		
						test_ret = SetRedirectAndTest(&urls, &data,	ip, port, ext_port, "tcp", desc_info, conn_addr , "0");
						
						if(test_ret == 100)
						{
//							printf("%s - %d\n", __FUNCTION__, __LINE__);						
							ret = 106;
						}
						else{
//							printf("%s - %d\n", __FUNCTION__, __LINE__);						
							ret = 101;
						}
					}
					else
					{
//						printf("%s - %d\n", __FUNCTION__, __LINE__);
						ret = 105;					
					}
				}
				else // EQUAL_NONE
				{
					test_ret = SetRedirectAndTest(&urls, &data,	ip, port, ext_port, "tcp", desc_info, conn_addr , "0");
					
					if(test_ret == 100)
					{
//						printf("%s - %d\n", __FUNCTION__, __LINE__);						
						ret = 106;
					}
					else{
//						printf("%s - %d\n", __FUNCTION__, __LINE__);						
						ret = 101;
					}
				}
			}
			else
			{
//				printf("%s - %d\n", __FUNCTION__, __LINE__);
				ret = 105;
			}

/*
			if(itx_port_check.is_same_set == 1)
			{
				ret = 101;
			}
			else
			{
				if(itx_port_check.is_same_desc == 1)
				{
					remove_ret = RemoveRedirect(&urls, &data, itx_port_check.port, "tcp");

					if(remove_ret == 0) // remove success
					{
						test_ret = SetRedirectAndTest(&urls, &data,
								ip, port,
								ext_port, "tcp", desc_info, conn_addr , "0");

						if(test_ret == 100)
							ret = 106;
						else
							ret = 101;
					}
					else
					{
						ret = 105;
					}		
				}
				else
				{
					test_ret = SetRedirectAndTest(&urls, &data,
							ip, port,
							ext_port, "tcp", desc_info, conn_addr , "0");
					
					if(test_ret == 100)
						ret = 106;
					else
						ret = 101;
				}
			}
*/
/*
			if(itx_port_check.is_same_port == 0)
			{    
				if(itx_port_check.is_same_desc == 1)
				{
					remove_ret = RemoveRedirect(&urls, &data, itx_port_check.port, "tcp");

					if(remove_ret == 0) // remove success
					{
						test_ret = SetRedirectAndTest(&urls, &data,
								ip, port,
								ext_port, "tcp", desc_info, conn_addr , "0");

						if(test_ret == 100)
							ret = 106;
						else
							ret = 101;
					}
					else
					{
						ret = 105;
					}
				}
				else
				{
					test_ret = SetRedirectAndTest(&urls, &data,
							ip, port,
							ext_port, "tcp", desc_info, conn_addr , "0");
					
					if(test_ret == 100)
						ret = 106;
					else
						ret = 101;
				}
			}
			else  // ���� ��Ʈ �մ�... 
			{
				if(itx_port_check.is_same_set != 1)
					ret = 104;
				else
					ret = 101;
			}
*/

			FreeUPNPUrls(&urls);
		}
		else
		{
//				printf("%s - %d\n", __FUNCTION__, __LINE__);			
			ret = 106;
			fprintf(stderr, "No valid UPNP Internet Gateway Device found.\n");
		}
		freeUPNPDevlist(devlist); devlist = 0;
	}
	else
	{
//					printf("%s - %d\n", __FUNCTION__, __LINE__);	
		ret =  107;
		fprintf(stderr, "No IGD UPnP Device found on the network !\n");
	}

	return ret;
}


int nf_upnp_port_delete(int int_port, int desc_type)
{
	int is_same_port, ret, remove_ret = 0;
	struct UPNPDev * devlist = 0;
	char lanaddr[64];	/* my ip address on the LAN */
	char port[6] = {0,};
	char ip[16] = {0,};
	unsigned int temp_ip[4];
	unsigned char mac_addr[6] = {0,};
	unsigned char desc_info[80] = {0,};

	int i;
	unsigned int cur_ip;
	const char * rootdescurl = 0;
	const char * multicastif = 0;
	const char * minissdpdpath = 0;
	char *desc_ip;

#ifdef WIN32
	WSADATA wsaData;
	int nResult = WSAStartup(MAKEWORD(2,2), &wsaData);
	if(nResult != NO_ERROR)
	{
		fprintf(stderr, "WSAStartup() failed.\n");
		return -1;
	}
#endif
	//    printf("upnpc : miniupnpc library test client. (c) 2006-2008 Thomas Bernard\n");
	//    printf("Go to http://miniupnp.free.fr/ or http://miniupnp.tuxfamily.org/\n"
	//	       "for more information.\n");
	/* command line processing */
#if 0  //asm test
	for(i=1; i<argc; i++)
	{
		if(argv[i][0] == '-')
		{
			if(argv[i][1] == 'u')
				rootdescurl = argv[++i];
			else if(argv[i][1] == 'm')
				multicastif = argv[++i];
			else if(argv[i][1] == 'p')
				minissdpdpath = argv[++i];
			else
			{
				command = argv[i][1];
				i++;
				commandargv = argv + i;
				commandargc = argc - i;
				break;
			}
		}
		else
		{
			fprintf(stderr, "option '%s' invalid\n", argv[i]);
		}
	}
	if(!command || (command == 'a' && commandargc<4)
			|| (command == 'd' && argc<2)
			|| (command == 'r' && argc<2))
	{
		fprintf(stderr, "Usage :\t%s [options] -a ip port external_port protocol\n\t\tAdd port redirection\n", argv[0]);
		fprintf(stderr, "       \t%s [options] -d external_port protocol\n\t\tDelete port redirection\n", argv[0]);
		fprintf(stderr, "       \t%s [options] -s\n\t\tGet Connection status\n", argv[0]);
		fprintf(stderr, "       \t%s [options] -l\n\t\tList redirections\n", argv[0]);
		fprintf(stderr, "       \t%s [options] -r port1 protocol1 [port2 protocol2] [...]\n\t\tAdd all redirections to the current host\n", argv[0]);
		fprintf(stderr, "\nprotocol is UDP or TCP\n");
		fprintf(stderr, "Options:\n");
		fprintf(stderr, "  -u url : bypass discovery process by providing the XML root description url.\n");
		fprintf(stderr, "  -m address : provide ip address of the interface to use for sending SSDP multicast packets.\n");
		fprintf(stderr, "  -p path : use this path for MiniSSDPd socket.\n");
		return 1;
	}
#endif

	devlist = upnpDiscover(2000, multicastif, minissdpdpath, 0);

	if(devlist != NULL)  // devlist ã�� �۾�.
	{
		struct UPNPDev * device;
		struct UPNPUrls urls;
		struct IGDdatas data;
		struct UPNP_PORT_CHECK itx_port_check;
		char tmp_ip[128] = {0,};

		memset(&itx_port_check, 0x00, sizeof(struct UPNP_PORT_CHECK));

		if(devlist)
		{
			for(device = devlist; device; device = device->pNext)
			{
        if(strlen(device->descURL) > 0)
        {   
  			  if(strlen(device->descURL) < 128)
    				strcpy(tmp_ip, device->descURL);
          else
            strncpy(tmp_ip, device->descURL, 127);
          
  				printf(" desc: %s\n st: %s\n\n",
  						device->descURL, device->st);
        }
			}
		}

		i = 1;

		printf("list print end :  ...IGD valid check...~~~~ \n");

		//  i = UPNP_GetValidIGD(devlist, &urls, &data, lanaddr, sizeof(lanaddr));

		//	printf("UPNP_GetValidIGD end:  i [%d] \n");

		sprintf(port,"%d",int_port);
		//   itoa(int_port, test_port, 10);
		if (is_open_mode) {
			cur_ip = ntohl(upnp_get_ip(BRIDGE_DEV));
		} else {
			cur_ip = ntohl(upnp_get_ip(ETHERNET_DEV));
		}

		printf("0x%x\n",cur_ip);
		upnp_change_uint_to_ip(temp_ip, cur_ip);
		sprintf(ip,"%d.%d.%d.%d",temp_ip[0],temp_ip[1],temp_ip[2],temp_ip[3]);
		upnp_netif_get_mac(mac_addr);

		////////////////////////////////////////////////////////////
		desc_ip = parse_desc(tmp_ip);
		if(!strcmp(ip , desc_ip)) {
			printf("UpNp is not supported Router\n");
			printf("ip[%s]\n",ip);
			freeUPNPDevlist(devlist);
			return 107;
		}
		////////////////////////////////////////////////////////////

		strncpy(itx_port_check.ip, ip, sizeof(itx_port_check.ip));
		
		if(desc_type == 0)
			sprintf(desc_info,"itxrtsp%02x%02x%02x%02x%02x%02x",mac_addr[0],mac_addr[1],mac_addr[2],mac_addr[3],mac_addr[4],mac_addr[5]);
		else if(desc_type == 1)
			sprintf(desc_info,"itxweb%02x%02x%02x%02x%02x%02x",mac_addr[0],mac_addr[1],mac_addr[2],mac_addr[3],mac_addr[4],mac_addr[5]);


		printf("port[%s] ip[%s]\n 0[%x] 1[%x] 2[%x] 3[%x] 4[%x] 5[%x] \n",port, ip, mac_addr[0],mac_addr[1],mac_addr[2],mac_addr[3],mac_addr[4],mac_addr[5]);


		if( (rootdescurl && UPNP_GetIGDFromUrl(rootdescurl, &urls, &data, lanaddr, sizeof(lanaddr)))
				|| (i = UPNP_GetValidIGD(devlist, &urls, &data, lanaddr, sizeof(lanaddr))))
		{
			printf("\n\nUPNP_GetValidIGD :  i [%d] \n\n",i);
			ret = i + 100;
			switch(i) {
				case 1:
					printf("Found valid IGD : %s\n", urls.controlURL);
					break;
				case 2:
					printf("Found a (not connected?) IGD : %s\n", urls.controlURL);
					printf("Trying to continue anyway\n");
					break;
				case 3:
					printf("UPnP device found. Is it an IGD ? : %s\n", urls.controlURL);
					printf("Trying to continue anyway\n");
					break;
				default:
					printf("Found device (igd ?) : %s\n", urls.controlURL);
					printf("Trying to continue anyway\n");
			}
			printf("Local LAN ip address : %s\n", lanaddr);
#if 0
			printf("getting \"%s\"\n", urls.ipcondescURL);
			descXML = miniwget(urls.ipcondescURL, &descXMLsize);
			if(descXML)
			{
				/*fwrite(descXML, 1, descXMLsize, stdout);*/
				free(descXML); descXML = NULL;
			}
#endif

#if 0
			GetConnectionStatus(&urls, &data);
#else
			DisplayInfos(&urls, &data);
#endif

			if(desc_info != NULL)
			{
				strcpy(itx_port_check.Description ,desc_info);
			}

			del_ListRedirections(&urls, &data, port, &itx_port_check);

//			printf("is_same_port[%d] \n",itx_port_check.is_same_port);

			if(itx_port_check.prev_set == 1)
			{    
				remove_ret = RemoveRedirect(&urls, &data, port, "tcp");

				if(remove_ret != 0) // remove error
				{
					ret = 105;
				}
				else
				{
					ret = 101;
				}
			}
			else  // ���� ��Ʈ�� ���ų� ��Ʈ�� ������ �̸��� �ٸ���. ... 
			{
				ret = 108;
			}

			FreeUPNPUrls(&urls);
		}
		else
		{
			ret = 106;
			fprintf(stderr, "No valid UPNP Internet Gateway Device found.\n");
		}
		freeUPNPDevlist(devlist); devlist = 0;
	}
	else
	{
		ret =  107;
		fprintf(stderr, "No IGD UPnP Device found on the network !\n");
	}

	return ret;
}

/*
int nf_upnp_port_reforwording(int int_port, int desc_type)
{
	int is_same_port, ret, remove_ret = 0;
	struct UPNPDev * devlist = 0;
	char lanaddr[64];	
	char port[6] = {0,};
	char ext_port[6] = {0,};
	char ip[16] = {0,};
	unsigned int temp_ip[4];
	unsigned char mac_addr[6] = {0,};
	unsigned char desc_info[80] = {0,};
    char conn_addr[255];

  

	int i;
	int test_ret = 0;
	unsigned int cur_ip;
	const char * rootdescurl = 0;
	const char * multicastif = 0;
	const char * minissdpdpath = 0;
	char *desc_ip;

#ifdef WIN32
	WSADATA wsaData;
	int nResult = WSAStartup(MAKEWORD(2,2), &wsaData);
	if(nResult != NO_ERROR)
	{
		fprintf(stderr, "WSAStartup() failed.\n");
		return -1;
	}
#endif


	devlist = upnpDiscover(2000, multicastif, minissdpdpath, 0);

	memset(conn_addr, 0x00, 255);

	if(devlist != NULL)  // devlist ã�� �۾�.
	{
		struct UPNPDev * device;
		struct UPNPUrls urls;
		struct IGDdatas data;
		struct UPNP_PORT_CHECK itx_port_check;
		char tmp_ip[128] = {0,};

		memset(&itx_port_check, 0x00, sizeof(struct UPNP_PORT_CHECK));


		if(devlist)
		{
			for(device = devlist; device; device = device->pNext)
			{
				if(strlen(device->descURL) > 0)
				{   
					printf("List of UPNP devices found on the network : descURL [%s]\n",device->descURL);

				if(strlen(device->descURL) < 128)
					strcpy(tmp_ip, device->descURL);
				else
					strncpy(tmp_ip, device->descURL, 127);

					printf(" desc: %s\n st: %s\n\n",
					device->descURL, device->st);
				}
			}
		}

		i = 1;

		printf("list print end :  ...IGD valid check...~~~~ \n");

		//    i = UPNP_GetValidIGD(devlist, &urls, &data, lanaddr, sizeof(lanaddr));


		sprintf(port,"%d",int_port);
		sprintf(ext_port,"%d",int_port);
		//   itoa(int_port, test_port, 10);
		cur_ip = ntohl(upnp_get_ip(ETHERNET_DEV));

		printf("0x%x\n",cur_ip);
		upnp_change_uint_to_ip(temp_ip, cur_ip);
		sprintf(ip,"%d.%d.%d.%d",temp_ip[0],temp_ip[1],temp_ip[2],temp_ip[3]);
		upnp_netif_get_mac(mac_addr);


		////////////////////////////////////////////////////////////
		desc_ip = parse_desc(tmp_ip);
		if(!strcmp(ip , desc_ip)) {
			printf("UpNp is not supported Router\n");
			printf("ip[%s]\n",ip);
			freeUPNPDevlist(devlist);
			return 107;
		}
		////////////////////////////////////////////////////////////

		strncpy(itx_port_check.ip, ip, sizeof(itx_port_check.ip));

		if(desc_type == 0)
			sprintf(desc_info,"itxrtsp%02x%02x%02x%02x%02x%02x",mac_addr[0],mac_addr[1],mac_addr[2],mac_addr[3],mac_addr[4],mac_addr[5]);
		else if(desc_type == 1)
			sprintf(desc_info,"itxweb%02x%02x%02x%02x%02x%02x",mac_addr[0],mac_addr[1],mac_addr[2],mac_addr[3],mac_addr[4],mac_addr[5]);


	//	printf("port[%s] ip[%s]\n 0[%x] 1[%x] 2[%x] 3[%x] 4[%x] 5[%x] \n",port, ip, mac_addr[0],mac_addr[1],mac_addr[2],mac_addr[3],mac_addr[4],mac_addr[5]);


		if( (rootdescurl && UPNP_GetIGDFromUrl(rootdescurl, &urls, &data, lanaddr, sizeof(lanaddr)))
				|| (i = UPNP_GetValidIGD(devlist, &urls, &data, lanaddr, sizeof(lanaddr))))
		{
			printf("\n\nUPNP_GetValidIGD :  i [%d] \n\n",i);
			ret = i + 100;
			switch(i) {
				case 1:
					printf("Found valid IGD : %s\n", urls.controlURL);
					break;
				case 2:
					printf("Found a (not connected?) IGD : %s\n", urls.controlURL);
					printf("Trying to continue anyway\n");
					break;
				case 3:
					printf("UPnP device found. Is it an IGD ? : %s\n", urls.controlURL);
					printf("Trying to continue anyway\n");
					break;
				default:
					printf("Found device (igd ?) : %s\n", urls.controlURL);
					printf("Trying to continue anyway\n");
			}
			printf("Local LAN ip address : %s\n", lanaddr);


#if 0
			GetConnectionStatus(&urls, &data);
#else
			DisplayInfos(&urls, &data);
#endif

			if(desc_info != NULL)
			{
				strcpy(itx_port_check.Description ,desc_info);
			}
//			printf("11 is_same_port[%d] is_same_desc[%d] desc_info[%s] delete_port[%s]\n",itx_port_check.is_same_port, itx_port_check.is_same_desc, desc_info,itx_port_check.port);


			ListRedirections(&urls, &data, port, &itx_port_check);

//			printf("22 is_same_port[%d] is_same_desc[%d] desc_info[%s] delete_port[%s]\n",itx_port_check.is_same_port, itx_port_check.is_same_desc, desc_info,itx_port_check.port);

			if(itx_port_check.is_same_desc == 1)
			{
				remove_ret = RemoveRedirect(&urls, &data, itx_port_check.port, "tcp");

				if(remove_ret == 0) // remove success
				{
					test_ret = SetRedirectAndTest(&urls, &data,
							ip, port,
							ext_port, "tcp", desc_info, conn_addr , "0");

					
					if(test_ret == 100)
						ret = 106;
					else
						ret = 101;
				}
				else
				{
					ret = 105;
				}
			}
			else
			{
		        ret = 110;
			}
			FreeUPNPUrls(&urls);
		}
		else
		{
			ret = 106;
			fprintf(stderr, "No valid UPNP Internet Gateway Device found.\n");
		}
		freeUPNPDevlist(devlist); devlist = 0;
	}
	else
	{
		ret =  107;
		fprintf(stderr, "No IGD UPnP Device found on the network !\n");
	}

	return ret;
}
*/

int nf_upnp_find_igd(void)
{
	int ret = 0;
	struct UPNPDev * devlist = NULL;
	char lanaddr[64];	/* my ip address on the LAN */

	char ip[16] = {0,};
	unsigned int temp_ip[4];
	unsigned int cur_ip;
	const char * multicastif = NULL;	
	const char * minissdpdpath = NULL;
	char *desc_ip = NULL;

#ifdef WIN32
	WSADATA wsaData;
	int nResult = WSAStartup(MAKEWORD(2,2), &wsaData);
	if(nResult != NO_ERROR)
	{
		fprintf(stderr, "WSAStartup() failed.\n");
		return -1;
	}
#endif

	devlist = upnpDiscover(2000, multicastif, minissdpdpath, 0);

	if(devlist != NULL)  // devlist ã�� �۾�.
	{
		struct UPNPDev * device;
		struct UPNPUrls urls;
		struct IGDdatas data;
		char tmp_ip[128] = {0,};

		if(devlist)
		{
			for(device = devlist; device; device = device->pNext)
			{
				if(strlen(device->descURL) > 0)
				{   
					if(strlen(device->descURL) < 128)
						strcpy(tmp_ip, device->descURL);
					else
						strncpy(tmp_ip, device->descURL, 127);
				}
			}
		}

		if (is_open_mode) {
			cur_ip = ntohl(upnp_get_ip(BRIDGE_DEV));
		} else {
			cur_ip = ntohl(upnp_get_ip(ETHERNET_DEV));
		}
		upnp_change_uint_to_ip(temp_ip, cur_ip);
		sprintf(ip,"%d.%d.%d.%d",temp_ip[0],temp_ip[1],temp_ip[2],temp_ip[3]);
		desc_ip = parse_desc(tmp_ip);
		
		if(!strcmp(ip , desc_ip))
			ret = 0;
		else
		{
			if(UPNP_GetValidIGD(devlist, &urls, &data, lanaddr, sizeof(lanaddr)))
			{
				FreeUPNPUrls(&urls);
				ret = 1;
			}
			else
				ret = 0;
		}

		freeUPNPDevlist(devlist);
		devlist = NULL;
	}
	else
		ret =  0;

	return ret;
}

int nf_upnp_is_use_port(int int_port)
{
	int ret = -1;
	struct UPNPDev * devlist = NULL;
	char lanaddr[64];	/* my ip address on the LAN */

	char ip[16] = {0,};
	unsigned int temp_ip[4];
	unsigned int cur_ip;
	const char * multicastif = NULL;	
	const char * minissdpdpath = NULL;
	char *desc_ip = NULL;

#ifdef WIN32
	WSADATA wsaData;
	int nResult = WSAStartup(MAKEWORD(2,2), &wsaData);
	if(nResult != NO_ERROR)
	{
		fprintf(stderr, "WSAStartup() failed.\n");
		return -1;
	}
#endif

	devlist = upnpDiscover(2000, multicastif, minissdpdpath, 0);

	if(devlist != NULL)  // devlist ã�� �۾�.
	{
		struct UPNPDev * device;
		struct UPNPUrls urls;
		struct IGDdatas data;
		struct UPNP_PORT_CHECK itx_port_check;
		char tmp_ip[128] = {0,};

		if(devlist)
		{
			for(device = devlist; device; device = device->pNext)
			{
				if(strlen(device->descURL) > 0)
				{   
					if(strlen(device->descURL) < 128)
						strcpy(tmp_ip, device->descURL);
					else
						strncpy(tmp_ip, device->descURL, 127);
				}
			}
		}

		if (is_open_mode) {
			cur_ip = ntohl(upnp_get_ip(BRIDGE_DEV));
		} else {
			cur_ip = ntohl(upnp_get_ip(ETHERNET_DEV));
		}
		upnp_change_uint_to_ip(temp_ip, cur_ip);
		sprintf(ip,"%d.%d.%d.%d",temp_ip[0],temp_ip[1],temp_ip[2],temp_ip[3]);
		desc_ip = parse_desc(tmp_ip);

		strncpy(itx_port_check.ip, ip, sizeof(itx_port_check.ip));
		
		if(!strcmp(ip , desc_ip))
			ret = -1;
		else
		{
			if(UPNP_GetValidIGD(devlist, &urls, &data, lanaddr, sizeof(lanaddr)))
			{
				char port[6] = {0,};
				
				sprintf(port,"%d",int_port);
				
				ListRedirections(&urls, &data, port, &itx_port_check);				
				FreeUPNPUrls(&urls);

				if(itx_port_check.equal_set > EQUAL_NONE)
					ret = 1;
				else
					ret = 0;
			}
			else
				ret = -1;
		}

		freeUPNPDevlist(devlist);
		devlist = NULL;
	}
	else
		ret =  -1;

	return ret;	
}

int nf_upnp_get_status_port(int int_port, int type)
{
	int ret = -1;
	struct UPNPDev * devlist = NULL;
	char lanaddr[64];	/* my ip address on the LAN */

	char ip[16] = {0,};
	unsigned int temp_ip[4];
	unsigned int cur_ip;
	const char * multicastif = NULL;	
	const char * minissdpdpath = NULL;
	char *desc_ip = NULL;

#ifdef WIN32
	WSADATA wsaData;
	int nResult = WSAStartup(MAKEWORD(2,2), &wsaData);
	if(nResult != NO_ERROR)
	{
		fprintf(stderr, "WSAStartup() failed.\n");
		return -1;
	}
#endif

	devlist = upnpDiscover(2000, multicastif, minissdpdpath, 0);

	if(devlist != NULL)  // devlist ã�� �۾�.
	{
		struct UPNPDev * device;
		struct UPNPUrls urls;
		struct IGDdatas data;
		struct UPNP_PORT_CHECK itx_port_check;
		char tmp_ip[128] = {0,};

		if(devlist)
		{
			for(device = devlist; device; device = device->pNext)
			{
				if(strlen(device->descURL) > 0)
				{   
					if(strlen(device->descURL) < 128)
						strcpy(tmp_ip, device->descURL);
					else
						strncpy(tmp_ip, device->descURL, 127);
				}
			}
		}

		if (is_open_mode) {
			cur_ip = ntohl(upnp_get_ip(BRIDGE_DEV));
		} else {
			cur_ip = ntohl(upnp_get_ip(ETHERNET_DEV));
		}
		upnp_change_uint_to_ip(temp_ip, cur_ip);
		sprintf(ip,"%d.%d.%d.%d",temp_ip[0],temp_ip[1],temp_ip[2],temp_ip[3]);
		desc_ip = parse_desc(tmp_ip);

		strncpy(itx_port_check.ip, ip, sizeof(itx_port_check.ip));
		
		if(!strcmp(ip , desc_ip))
			ret = -1;
		else
		{
			if(UPNP_GetValidIGD(devlist, &urls, &data, lanaddr, sizeof(lanaddr)))
			{
				char port[6] = {0,};
				unsigned char desc_info[80] = {0,};
				unsigned char mac_addr[6] = {0,};

				sprintf(port,"%d",int_port);
				upnp_netif_get_mac(mac_addr);
				
				if(type == 0)
					sprintf(desc_info,"itxrtsp%02x%02x%02x%02x%02x%02x",mac_addr[0],mac_addr[1],mac_addr[2],mac_addr[3],mac_addr[4],mac_addr[5]);
				else if(type == 1)
					sprintf(desc_info,"itxweb%02x%02x%02x%02x%02x%02x",mac_addr[0],mac_addr[1],mac_addr[2],mac_addr[3],mac_addr[4],mac_addr[5]);

				if(desc_info != NULL)
					strcpy(itx_port_check.Description ,desc_info);	
				
				ListRedirections(&urls, &data, port, &itx_port_check);				
				FreeUPNPUrls(&urls);

				if(itx_port_check.equal_set > EQUAL_NONE)
				{
					if(itx_port_check.equal_set == EQUAL_PORT_DESC_IP)
						ret = 2;
					else
						ret = 1;
				}
				else
					ret = 0;
/*
				if( itx_port_check.is_same_port == 1 )
				{
					if( itx_port_check.is_same_set == 1 )
						ret = 2;
					else
						ret = 1;
				}
				else
					ret = 0;
*/					
			}
			else
				ret = -1;
		}

		freeUPNPDevlist(devlist);
		devlist = NULL;
	}
	else
		ret =  -1;

	return ret;	
}

int nf_upnp_get_external_ip(char *extern_ip)
{
	int ret;
	struct UPNPDev * devlist = 0;
	char lanaddr[64];	/* my ip address on the LAN */
	char ip[16] = {0,};
	unsigned int temp_ip[4];

	int i;
	unsigned int cur_ip;
	const char * rootdescurl = 0;
	const char * multicastif = 0;
	const char * minissdpdpath = 0;
	char *desc_ip;

#ifdef WIN32
	WSADATA wsaData;
	int nResult = WSAStartup(MAKEWORD(2,2), &wsaData);
	if(nResult != NO_ERROR)
	{
		fprintf(stderr, "WSAStartup() failed.\n");
		return -1;
	}
#endif

	devlist = upnpDiscover(2000, multicastif, minissdpdpath, 0);

	if(devlist != NULL)  // devlist ã�� �۾�.
	{
		struct UPNPDev * device;
		struct UPNPUrls urls;
		struct IGDdatas data;
		char tmp_ip[128] = {0,};


		if(devlist)
		{
			for(device = devlist; device; device = device->pNext)
			{
				if(strlen(device->descURL) > 0)
				{   
					printf("List of UPNP devices found on the network : descURL [%s]\n",device->descURL);

					if(strlen(device->descURL) < 128)
					strcpy(tmp_ip, device->descURL);
					else
					strncpy(tmp_ip, device->descURL, 127);

					printf(" desc: %s\n st: %s\n\n",
					device->descURL, device->st);
				}
			}
		}

		i = 1;

		printf("list print end :  ...IGD valid check...~~~~ \n");

		//    i = UPNP_GetValidIGD(devlist, &urls, &data, lanaddr, sizeof(lanaddr));


		if (is_open_mode) {
			cur_ip = ntohl(upnp_get_ip(BRIDGE_DEV));
		} else {
			cur_ip = ntohl(upnp_get_ip(ETHERNET_DEV));
		}

		printf("0x%x\n",cur_ip);
		upnp_change_uint_to_ip(temp_ip, cur_ip);
		sprintf(ip,"%d.%d.%d.%d",temp_ip[0],temp_ip[1],temp_ip[2],temp_ip[3]);
		desc_ip = parse_desc(tmp_ip);
		
		if(!strcmp(ip , desc_ip)) {
			printf("UpNp is not supported Router\n");
			printf("ip[%s]\n",ip);
			freeUPNPDevlist(devlist);
			return -4;
		}

		if( (rootdescurl && UPNP_GetIGDFromUrl(rootdescurl, &urls, &data, lanaddr, sizeof(lanaddr)))
				|| (i = UPNP_GetValidIGD(devlist, &urls, &data, lanaddr, sizeof(lanaddr))))
		{
			printf("\n\nUPNP_GetValidIGD :  i [%d] \n\n",i);
			printf("Local LAN ip address : %s\n", lanaddr);
			ret = nf_extIP_displayInfos(&urls, &data, extern_ip);
			FreeUPNPUrls(&urls);
		}
		else
		{
			fprintf(stderr, "No valid UPNP Internet Gateway Device found.\n");			
			ret = -2;
		}

		freeUPNPDevlist(devlist);
		devlist = NULL;		
	}
	else
	{
		fprintf(stderr, "No IGD UPnP Device found on the network !\n");		
		ret = -1;
	}


	return ret;
}

void nf_upnp_set_open_mode(int mode)
{
	is_open_mode = mode;
}

#endif
