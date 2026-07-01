#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>

#include <netdb.h>
#include <arpa/inet.h>

#include <linux/if.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>
#include <linux/if_arp.h>
#include <linux/ip.h>
#include <linux/udp.h>

#include <nf_ipcam_defs.h>


#define DHCP_SVR_PORT 		(67)
#define DHCP_CLI_PORT 		(68)
#define SOCK_BUF_SZ			(0x600)
#define DATA_SIZE			(548)
#define PRINT_IP(x)	((x)&0xff>>0),(((x)&0xff00)>>8),(((x)&0xff0000)>>16),(((x)&0xff000000)>>24)

struct psuedohdr  {
	struct in_addr source_address;
	struct in_addr dest_address;
	unsigned char place_holder;
	unsigned char protocol;
	unsigned short length;
} psuedohdr;

struct _DHCP_TRANSACTION
{
	unsigned int tran_id;
	int port_num;				// 0~15

	unsigned int my_ip;			// host ip
	unsigned int cl_ip;			// client ip
	unsigned int req_ip;		// requested ip
	unsigned int subnet;		// subnet mask
	unsigned char my_mac[6];	// host mac
	unsigned char cl_mac[6];	// client mac
};
typedef struct _DHCP_TRANSACTION DHCP_TRANSACTION;

static int send_sock = 0;
static DHCP_TRANSACTION tran;


static int check_if_valid_req(DHCP_TRANSACTION*);
static int init_send_sock(void);

static void send_offer(int eth);
static void send_nack(int eth);
static void send_ack(int eth);
static void nf_ipcam_dhcpd(void);

static pthread_t dhcpd_th;
extern void nf_ipcam_dhcpd_init(void)
{
	pthread_create(&dhcpd_th, NULL, (void*)&nf_ipcam_dhcpd, NULL);
}

static void nf_ipcam_dhcpd(void)
{
	int i = 0;
	int len = 0;
	int rcv_sock = 0;
	int port_hub = 0;
	struct sockaddr_in sin;

	unsigned char msg_buff[SOCK_BUF_SZ];

	unsigned char *p;
	unsigned short *p_short;
	unsigned int *p_int;
	unsigned int tran_id;		// transaction id
	unsigned char op_tag = 0;	// option tag
	unsigned char op_len = 0;	// option length
	unsigned char msg_type_rcv;
	unsigned char msg_type_send;

	//init_send_sock();
	memset(&tran, 0x00, sizeof(tran));
	memset(&sin, 0x00, sizeof(sin));
	sin.sin_family = AF_INET;
	sin.sin_addr.s_addr = INADDR_ANY;
	sin.sin_port = htons(DHCP_SVR_PORT);

	IPCAM_DBG(MAJOR, "start\n");

	if ((rcv_sock = socket(AF_INET, SOCK_DGRAM, 0)) == -1)
	{
		IPCAM_DBG(MINOR, "socket error\n");
		perror("socket");
		return ;
	}

	if (bind(rcv_sock, (struct sockaddr*) &sin, sizeof(sin)) == -1)
	{
		IPCAM_DBG(MINOR, "bind error\n");
		perror("bind");
		return ;
	}

	while (1)
	{
		memset(msg_buff, 0x00, SOCK_BUF_SZ);
		msg_type_rcv = 0;
		msg_type_send = 0;
		usleep(50*1000);
		len = recvfrom(rcv_sock, msg_buff, SOCK_BUF_SZ, 0, NULL, NULL);

		if (len == 0)
		{
			printf("%s [%s] ERROR: %s:%d socket broken\n", CAM_LOG_DOMAIN, __FUNCTION__, __FILE__, __LINE__);
			sleep(1);
			continue;
		}

		if (len < 0)
		{
			usleep(10*1000);
			continue;
		}

		if (nf_ipcam_is_vendor_zig())
		{
			sleep(1);
			continue;
		}

#if 0
		{
			int i=0;
			printf("     0  1  2  3  4  5  6  7   8  9  a  b  c  d  e  f");
			while (i < len)
			{
				if (i % 16 == 0)
				{
					printf("\n%02x  ", i/16);
				}
				else if (i % 8 == 0)
				{
					printf(" ");
				}
				printf("%02x ", msg_buff[i++]);
			}
			printf("\n\n\n");
		}
#endif

		p = &msg_buff[0];

		/***************************** bootp start *****************************/
		/* MSG type check: Boot request */
		if (*p++ != 0x01)
		{
			IPCAM_DBG(MINOR, "MSG_TYPE is not a 'Bootstrap_Request'\n");
			continue;
		}

		/* HW type check: Ethernet */
		if (*p++ != 0x01)
		{
			IPCAM_DBG(MINOR, "HW_TYPE is not an 'Ethernet'\n");
			continue;
		}

		/* HW address length: 6 bytes */
		if (*p++ != 0x06)
		{
			IPCAM_DBG(MINOR, "HW_ADDR_LEN fault(%02x)\n", *--p);
			continue;
		}

		/* Hops check: This must be 0 */
		if (*p++ != 0x00)
		{
			IPCAM_DBG(MINOR, "None-zero HOPS\n");
			continue;
		}

		/* transaction id */
		p_int = (void*)p;
		tran_id = ntohl(*p_int++);
		p = (void*)p_int;

		/* seconds elapsed */
		p += 2;
		/* bootp flags: unicast */
		p += 2;
		/* ip addresses */
		p += 16;

		/* client mac address */
		memcpy(&tran.cl_mac[0], p, 6);
		p += 16;

		/* server host name */
		p += 0x40;
		/* boot file name */
		p += 0x80;
		/* magic cookie */
		p += 4;

		tran.tran_id = tran_id;
		switch_mtx_lock();
		tran.port_num = get_interrupt_port(&tran.cl_mac[0]);
		switch_mtx_unlock();
		port_hub = hub_find_port((char*)&tran.cl_mac[0]);
		IPCAM_DBG(MINOR, "local/hub port(%d/%d)\n", tran.port_num, port_hub);
		IPCAM_DBG(MINOR, "port_mac (%02x:%02x:%02x:%02x:%02x:%02x)\n",
				tran.cl_mac[0], tran.cl_mac[1],	tran.cl_mac[2],	
				tran.cl_mac[3],	tran.cl_mac[4],	tran.cl_mac[5]);

		tran.my_ip = get_host_info();
#ifdef DUAL_LAN_NETWORK
if(!nf_get_custom_mode())
{
		if(port_hub >= 0)
			tran.my_ip = get_hub_info();
}
#endif
		if(nf_get_running_mode())
			tran.my_ip = get_bridge_info();

		if (tran.port_num < 0 && port_hub < 0)
		{
			IPCAM_DBG(MINOR, "WAN port request\n");
			memset(&tran, 0x00, sizeof(tran));
			continue;
		}
		else if (tran.port_num < 0)
		{
			dtable *discovery = get_dtable();
            if(discovery[port_hub].layer == IPCAM_DISC_LAYER_VHUB)
                tran.port_num = port_hub;
            else
                continue;
		}
		tran.cl_ip = get_available_ip(tran.port_num);
		tran.subnet = get_host_netmask();

		// IPCAM DISCOVERY STATE CHECK
		{
			dtable *discovery = get_dtable();
			if(discovery[tran.port_num].state == IPCAM_DISC_STATE_CAPA ||
				discovery[tran.port_num].state == IPCAM_DISC_STATE_DONE)
			{
				IPCAM_DBG(WARN, "ch(%d) Discovery Status : [%s]\n",
						tran.port_num, discovery[tran.port_num].state == IPCAM_DISC_STATE_CAPA  
						? "IPCAM_DISC_STATE_CAPA" : "IPCAM_DISC_STATE_DONE");
				continue;
			}
		}

		/* bootp option fields */
		op_tag = *p++;
		while (op_tag != 0xff)
		{
			op_len = *p++;
			switch(op_tag)
			{
				case 50:	// DHCP requested IP address
					tran.req_ip = *p | (*(p+1) << 8) | (*(p+2) << 16) | (*(p+3) << 24);
					p += op_len;
					IPCAM_DBG(MINOR, "Option: request ip(%d.%d.%d.%d)\n",
								PRINT_IP(tran.req_ip));
					break;
				case 53:	// DHCP message type
					IPCAM_DBG(MINOR, "Option: dhcp msg\n");
					msg_type_rcv = *p++;
					break;
				case 55:	// Parameter request list
				case 57:	// Maximum DHCP message size
				case 60:	// Vendor class identifier
				case 61:	// Client identifier
				default:	// Skip this option
					p += op_len;
					break;
			}
			op_tag = *p++;
		}

		switch(msg_type_rcv)
		{
			case 1:		// DHCP discover
				IPCAM_DBG(MINOR, "DHCP DISCOVER | send_offer(%d.%d.%d.%d)\n", PRINT_IP(tran.cl_ip));
				send_offer(port_hub);
				break;
			case 3:		// DHCP request
				IPCAM_DBG(MINOR, "DHCP REQUEST\n");
				if (check_if_valid_req(&tran))
				{
					tran.cl_ip = tran.req_ip;
					IPCAM_DBG(MINOR, "send_ack(%d.%d.%d.%d)\n", PRINT_IP(tran.cl_ip));
					set_switch_polling_delay(tran.port_num, 5);

					send_ack(port_hub);

					{
						dtable *discovery = get_dtable();

						if (discovery == NULL) break;
						if (discovery[tran.port_num].layer <= 0) break;

						discovery[tran.port_num].ipaddr = tran.cl_ip;
						memcpy(discovery[tran.port_num].macaddr, tran.cl_mac, 6);
						discovery[tran.port_num].vnet_id = 1;
						discovery[tran.port_num].state = IPCAM_DISC_STATE_IPDONE;
						discovery[tran.port_num].state_cnt = 0;
						nf_eventlog_put_ipcam_msg("DHCP assignment complete",  tran.port_num);
					}
				}
				else
				{
					IPCAM_DBG(MINOR, "send_nack(%d.%d.%d.%d)\n", PRINT_IP(tran.cl_ip));
					send_nack(port_hub);
				}
				break;
			default:
				break;
		}

		memset(&tran, 0x00, sizeof(tran));
		/****************************** bootp end ******************************/
	}
}

static int init_send_sock(void)
{
	IPCAM_DBG(MAJOR, "start\n");

	send_sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
	if(send_sock == -1)
	{
		IPCAM_DBG(ERROR, "send_sock fail\n");
		perror("socket");
		return (-1);
	}

	IPCAM_DBG(MAJOR, "end send_sock(%d)\n", send_sock);
	return send_sock;
}

static unsigned short in_cksum(unsigned short *addr,int len)
{
	register int sum = 0;
	u_short answer = 0;
	register u_short *w = addr;
	register int nleft = len;

	/*
	 * Our algorithm is simple, using a 32 bit accumulator (sum), we add
	 * sequential 16 bit words to it, and at the end, fold back all the
	 * carry bits from the top 16 bits into the lower 16 bits.
	 */
	while (nleft > 1)  {
		sum += *w++;
		nleft -= 2;
	}

	/* mop up an odd byte, if necessary */
	if (nleft == 1) {
		*(u_char *)(&answer) = *(u_char *)w ;
		sum += answer;
	}

	/* add back carry outs from top 16 bits to low 16 bits */
	sum = (sum >> 16) + (sum & 0xffff);     /* add hi 16 to low 16 */
	sum += (sum >> 16);                     /* add carry */
	answer = ~sum;                          /* truncate to 16 bits */
	return(answer);
}

static unsigned short trans_check(unsigned char proto,
		char *packet,
		int length,
		struct in_addr source_address,
		struct in_addr dest_address)
{
	char *psuedo_packet;
	unsigned short answer;

	psuedohdr.protocol = proto;
	psuedohdr.length = htons(length);
	psuedohdr.place_holder = 0;

	psuedohdr.source_address = source_address;
	psuedohdr.dest_address = dest_address;

	if((psuedo_packet = malloc(sizeof(psuedohdr) + length)) == NULL)  {
		perror("malloc");
		exit(1);
	}

	memcpy(psuedo_packet,&psuedohdr,sizeof(psuedohdr));
	memcpy((psuedo_packet + sizeof(psuedohdr)),
			packet,length);

	answer = (unsigned short)in_cksum((unsigned short *)psuedo_packet,
			(length + sizeof(psuedohdr)));
	free(psuedo_packet);
	return answer;
}

static void send_offer(int eth)
{
	char* p;
	char* udph_p;
	unsigned short* p_short;
	unsigned int* p_int;
	unsigned char out_buf[SOCK_BUF_SZ];
	int len = (-1);

	struct in_addr s, d;
	struct ethhdr *eh;
	struct iphdr ip;
	struct udphdr udp;

	struct sockaddr_ll sll;

	p = &out_buf[0];
	memset(out_buf, 0x00, SOCK_BUF_SZ);
	eh = (void*) p;

	s.s_addr = tran.cl_ip;
	d.s_addr = tran.my_ip;

	/* Ethernet header */
	memcpy((void*)p, (void*)&tran.cl_mac[0], ETH_ALEN);
	p += ETH_ALEN;
	memcpy((void*)p, (void*)&tran.my_mac[0], ETH_ALEN);
	p += ETH_ALEN;
	eh->h_proto = htons(ETH_P_IP);
	p += sizeof(short);

	/* IP header */
	memset((void*)&ip, 0x00, sizeof(struct iphdr));
	ip.version	= IPVERSION;
	ip.ihl		= 5;
	ip.protocol	= IPPROTO_UDP;
	//ip.tot_len	= htons(sizeof(struct iphdr) + sizeof(struct udphdr) + DATA_SIZE);
	ip.tot_len	= htons(576);
	ip.id		= 0;
	ip.frag_off	= htons(0x4000);
	ip.ttl		= IPDEFTTL;
	ip.saddr	= tran.my_ip;
	ip.daddr	= tran.cl_ip;
	ip.check	= (unsigned short)in_cksum((unsigned short *)&ip, sizeof(struct iphdr));
	memcpy((void*)p, (void*)&ip, sizeof(struct iphdr));
	p += sizeof(struct iphdr);

	/* UDP header */
	udph_p = p;
	memset((void*)&udp, 0x00, sizeof(struct udphdr));
	udp.source = htons(DHCP_SVR_PORT);
	udp.dest = htons(DHCP_CLI_PORT);
	//udp.len = htons(sizeof(struct udphdr) + DATA_SIZE);
	udp.len = htons(556);
	memcpy((void*)p, (void*)&udp, sizeof(struct udphdr));
	p += sizeof(struct udphdr);

	/* Bootstrap protocol */
	*p++ = 0x02;						// Boot reply
	*p++ = 0x01;						// HW type: Ethernet
	*p++ = 0x06;						// HW addr length
	*p++ = 0x00;						// Hops
	p_int = (void*)p;
	*p_int++ = htonl(tran.tran_id);	// transaction id
	p_short = (void*)p_int;
	*p_short++ = 0x0000;				// seconds elapsed
	*p_short++ = 0x0000;				// Bootp flags: unicast
	p_int = (void*)p_short;
	*p_int++ = 0x00000000;				// Client IP address
	*p_int++ = (tran.cl_ip);			// Your IP address
	*p_int++ = 0x00000000;				// Next server IP address
	*p_int++ = 0x00000000;				// Relay agent IP address
	p = (void*)p_int;
	memcpy(p, &tran.cl_mac[0], 6);		// Client MAC address
	p += 6;
	memset(p, 0x00, 0x40);				// Server host name not given
	p += 0x4a;
	memset(p, 0x00, 0x80);				// Boot file name not given
	p += 0x80;
	*p++ = 0x63;
	*p++ = 0x82;
	*p++ = 0x53;
	*p++ = 0x63;						// Magic cookie (OK)

	/* Bootstrap protocol options fields */
	*p++ = 53;						// DHCP Msg type
	*p++ = 1;						//   length
	*p++ = 2;						//   type: Offer

	*p++ = 54;						// Server identifier
	*p++ = 4;						//   length
	p_int = (void*)p;
	*p_int++ = (tran.my_ip);		//   host ip address
	p = (void*)p_int;

	*p++ = 51;						// Lease time
	*p++ = 4;						//   length
	p_int = (void*)p;
	*p_int++ = 0xffffffff;			//   infinity
	p = (void*)p_int;

	*p++ = 1;						// Subnet mask
	*p++ = 4;						//   length
	p_int = (void*)p;
	*p_int++ = tran.subnet;			//   host subnet mask
	p = (void*)p_int;

	*p++ = 3;						// Router ip
	*p++ = 4;						//   length
	p_int = (void*)p;
	*p_int = get_netif_ip(LOCAL_ETH_DEVICE)&get_netif_mask(LOCAL_ETH_DEVICE) | 0x01000000;	//   host router address
#ifdef DUAL_LAN_NETWORK
if(!nf_get_custom_mode())
{
	if(eth >= 0)
		*p_int = get_netif_ip(HUB_ETH_DEVICE)&get_netif_mask(HUB_ETH_DEVICE) | 0x01000000;	//   host router address
}
#endif

	if(nf_get_running_mode())
		*p_int = get_netif_ip(HUB_ETH_DEVICE)&get_netif_mask(HUB_ETH_DEVICE) | 0x01000000;	//   host router address

	p_int++;
	p = (void*)p_int;

#if 0
	*p++ = 6;						// Domain name server ip
	*p++ = 4;						//   length
	p_int = (void*)p;
	*p_int++ = (tran.my_ip);		//   host ip address
	p = (void*)p_int;
#endif

	*p++ = 0xff;					// End option

	/* UDP checksum */
	udp.check = trans_check(IPPROTO_UDP, udph_p, sizeof(struct udphdr) + DATA_SIZE, s, d);
	memcpy((void*)udph_p, (void*)&udp, sizeof(struct udphdr));

	memset(&sll, 0x00, sizeof(sll));
	sll.sll_family   = PF_PACKET;
	sll.sll_protocol = htons(ETH_P_IP);
	sll.sll_ifindex  = if_nametoindex(LOCAL_ETH_DEVICE); // index of hub_eth
#ifdef DUAL_LAN_NETWORK
if(!nf_get_custom_mode())
{
	if(eth >= 0)
		sll.sll_ifindex  = if_nametoindex(HUB_ETH_DEVICE); // index of hub_eth
}
#endif

	if(nf_get_running_mode())
		sll.sll_ifindex  = if_nametoindex(HUB_ETH_DEVICE); // index of hub_eth

	sll.sll_hatype   = ARPHRD_ETHER;
	sll.sll_pkttype  = PACKET_BROADCAST;
	sll.sll_halen    = ETH_ALEN;
	/*MAC - begin*/
	sll.sll_addr[0]  = tran.cl_mac[0];
	sll.sll_addr[1]  = tran.cl_mac[1];
	sll.sll_addr[2]  = tran.cl_mac[2];
	sll.sll_addr[3]  = tran.cl_mac[3];
	sll.sll_addr[4]  = tran.cl_mac[4];
	sll.sll_addr[5]  = tran.cl_mac[5];
	/*MAC - end*/
	sll.sll_addr[6]  = 0x00;/*not used*/
	sll.sll_addr[7]  = 0x00;/*not used*/

	len = sizeof(struct ethhdr) + sizeof(struct iphdr) + sizeof(struct udphdr) + DATA_SIZE;
	if (init_send_sock() > 0)
	{
		len = sendto(send_sock, out_buf, len, 0, (struct sockaddr*)&sll, sizeof(sll));
		IPCAM_DBG(MAJOR, "DHCP OFFER(%d)\n", len);

		if (len <= 0)
		{
			IPCAM_DBG(WARN, "DHCP OFFER sendto failed\n");
			perror("sendto");
		}
		close(send_sock);
	}
	else
	{
		IPCAM_DBG(WARN, "DHCP OFFER failed\n");
	}
}

static void send_nack(int eth)
{
	char* p;
	char* udph_p;
	unsigned short* p_short;
	unsigned int* p_int;
	unsigned char out_buf[SOCK_BUF_SZ];
	int len = (-1);

	struct in_addr s, d;
	struct ethhdr *eh;
	struct iphdr ip;
	struct udphdr udp;

	struct sockaddr_ll sll;

	p = &out_buf[0];
	memset(out_buf, 0x00, SOCK_BUF_SZ);
	eh = (void*) p;

	s.s_addr = 0xffffffff;
	d.s_addr = tran.my_ip;

	/* Ethernet header */
	*p++ = 0xff;*p++ = 0xff;*p++ = 0xff;*p++ = 0xff;*p++ = 0xff;*p++ = 0xff;
	memcpy((void*)p, (void*)&tran.my_mac[0], ETH_ALEN);
	p += ETH_ALEN;
	eh->h_proto = htons(ETH_P_IP);
	p += sizeof(short);

	/* IP header */
	memset((void*)&ip, 0x00, sizeof(struct iphdr));
	ip.version	= IPVERSION;
	ip.ihl		= 5;
	ip.protocol	= IPPROTO_UDP;
	//ip.tot_len	= htons(sizeof(struct iphdr) + sizeof(struct udphdr) + DATA_SIZE);
	ip.tot_len	= htons(576);
	ip.id		= 0;
	ip.frag_off	= htons(0x4000);
	ip.ttl		= IPDEFTTL;
	ip.saddr	= tran.my_ip;
	ip.daddr	= 0xffffffff;
	ip.check	= (unsigned short)in_cksum((unsigned short *)&ip, sizeof(struct iphdr));
	memcpy((void*)p, (void*)&ip, sizeof(struct iphdr));
	p += sizeof(struct iphdr);

	/* UDP header */
	udph_p = p;
	memset((void*)&udp, 0x00, sizeof(struct udphdr));
	udp.source = htons(DHCP_SVR_PORT);
	udp.dest = htons(DHCP_CLI_PORT);
	//udp.len = htons(sizeof(struct udphdr) + DATA_SIZE);
	udp.len = htons(556);
	memcpy((void*)p, (void*)&udp, sizeof(struct udphdr));
	p += sizeof(struct udphdr);

	/* Bootstrap protocol */
	*p++ = 0x02;						// Boot reply
	*p++ = 0x01;						// HW type: Ethernet
	*p++ = 0x06;						// HW addr length
	*p++ = 0x00;						// Hops
	p_int = (void*)p;
	*p_int++ = htonl(tran.tran_id);	// transaction id
	p_short = (void*)p_int;
	*p_short++ = 0x0000;				// seconds elapsed
	*p_short++ = 0x0000;				// Bootp flags: unicast
	p_int = (void*)p_short;
	*p_int++ = 0x00000000;				// Client IP address
	*p_int++ = 0x00000000;				// Your IP address
	*p_int++ = 0x00000000;				// Next server IP address
	*p_int++ = 0x00000000;				// Relay agent IP address
	p = (void*)p_int;
	memcpy(p, &tran.cl_mac[0], 6);		// Client MAC address
	p += 16;
	memset(p, 0x00, 0x40);				// Server host name not given
	p += 0x40;
	memset(p, 0x00, 0x80);				// Boot file name not given
	p += 0x80;
	*p++ = 0x63;
	*p++ = 0x82;
	*p++ = 0x53;
	*p++ = 0x63;						// Magic cookie (OK)

	/* Bootstrap protocol options fields */
	*p++ = 53;						// DHCP Msg type
	*p++ = 1;						//   length
	*p++ = 6;						//   type: Nack

	*p++ = 54;						// Server identifier
	*p++ = 4;						//   length
	p_int = (void*)p;
	*p_int++ = (tran.my_ip);		//   host ip address
	p = (void*)p_int;

	*p++ = 0xff;					// End option

	/* UDP checksum */
	udp.check = trans_check(IPPROTO_UDP, udph_p, sizeof(struct udphdr) + DATA_SIZE, s, d);
	memcpy((void*)udph_p, (void*)&udp, sizeof(struct udphdr));

	memset(&sll, 0x00, sizeof(sll));
	sll.sll_family   = PF_PACKET;
	sll.sll_protocol = htons(ETH_P_IP);
	sll.sll_ifindex  = if_nametoindex(LOCAL_ETH_DEVICE); // index of hub_eth
#ifdef DUAL_LAN_NETWORK
if(!nf_get_custom_mode())
{
	if(eth >= 0)
		sll.sll_ifindex  = if_nametoindex(HUB_ETH_DEVICE); // index of hub_eth
}
#endif

	if(nf_get_running_mode())
		sll.sll_ifindex  = if_nametoindex(HUB_ETH_DEVICE); // index of hub_eth

	sll.sll_hatype   = ARPHRD_ETHER;
	sll.sll_pkttype  = PACKET_BROADCAST;
	sll.sll_halen    = ETH_ALEN;
	/*MAC - begin*/
	sll.sll_addr[0]  = tran.cl_mac[0];
	sll.sll_addr[1]  = tran.cl_mac[1];
	sll.sll_addr[2]  = tran.cl_mac[2];
	sll.sll_addr[3]  = tran.cl_mac[3];
	sll.sll_addr[4]  = tran.cl_mac[4];
	sll.sll_addr[5]  = tran.cl_mac[5];
	/*MAC - end*/
	sll.sll_addr[6]  = 0x00;/*not used*/
	sll.sll_addr[7]  = 0x00;/*not used*/

	len = sizeof(struct ethhdr) + sizeof(struct iphdr) + sizeof(struct udphdr) + DATA_SIZE;
	if (init_send_sock() > 0)
	{
		len = sendto(send_sock, out_buf, len, 0, (struct sockaddr*)&sll, sizeof(sll));
		IPCAM_DBG(MAJOR, "DHCP NACK(%d)\n", len);

		if (len <= 0)
		{
			IPCAM_DBG(WARN, "DHCP NACK sendto failed\n");
			perror("sendto");
		}

		close(send_sock);
	}
	else
	{
		IPCAM_DBG(WARN, "DHCP NACK failed\n");
	}
}

static void send_ack(int eth)
{
	char* p;
	char* udph_p;
	unsigned short* p_short;
	unsigned int* p_int;
	unsigned char out_buf[SOCK_BUF_SZ];
	int len = (-1);

	struct in_addr s, d;
	struct ethhdr *eh;
	struct iphdr ip;
	struct udphdr udp;

	struct sockaddr_ll sll;

	p = &out_buf[0];
	memset(out_buf, 0x00, SOCK_BUF_SZ);
	eh = (void*) p;

	s.s_addr = tran.cl_ip;
	d.s_addr = tran.my_ip;

	/* Ethernet header */
	memcpy((void*)p, (void*)&tran.cl_mac[0], ETH_ALEN);
	p += ETH_ALEN;
	memcpy((void*)p, (void*)&tran.my_mac[0], ETH_ALEN);
	p += ETH_ALEN;
	eh->h_proto = htons(ETH_P_IP);
	p += sizeof(short);

	/* IP header */
	memset((void*)&ip, 0x00, sizeof(struct iphdr));
	ip.version	= IPVERSION;
	ip.ihl		= 5;
	ip.protocol	= IPPROTO_UDP;
	//ip.tot_len	= htons(sizeof(struct iphdr) + sizeof(struct udphdr) + DATA_SIZE);
	ip.tot_len	= htons(576);
	ip.id		= 0;
	ip.frag_off	= htons(0x4000);
	ip.ttl		= IPDEFTTL;
	ip.saddr	= tran.my_ip;
	ip.daddr	= tran.cl_ip;
	ip.check	= (unsigned short)in_cksum((unsigned short *)&ip, sizeof(struct iphdr));
	memcpy((void*)p, (void*)&ip, sizeof(struct iphdr));
	p += sizeof(struct iphdr);

	/* UDP header */
	udph_p = p;
	memset((void*)&udp, 0x00, sizeof(struct udphdr));
	udp.source = htons(DHCP_SVR_PORT);
	udp.dest = htons(DHCP_CLI_PORT);
	//udp.len = htons(sizeof(struct udphdr) + DATA_SIZE);
	udp.len = htons(556);
	memcpy((void*)p, (void*)&udp, sizeof(struct udphdr));
	p += sizeof(struct udphdr);

	/* Bootstrap protocol */
	*p++ = 0x02;						// Boot reply
	*p++ = 0x01;						// HW type: Ethernet
	*p++ = 0x06;						// HW addr length
	*p++ = 0x00;						// Hops
	p_int = (void*)p;
	*p_int++ = htonl(tran.tran_id);	// transaction id
	p_short = (void*)p_int;
	*p_short++ = 0x0000;				// seconds elapsed
	*p_short++ = 0x0000;				// Bootp flags: unicast
	p_int = (void*)p_short;
	*p_int++ = 0x00000000;				// Client IP address
	*p_int++ = (tran.cl_ip);			// Your IP address
	*p_int++ = 0x00000000;				// Next server IP address
	*p_int++ = 0x00000000;				// Relay agent IP address
	p = (void*)p_int;
	memcpy(p, &tran.cl_mac[0], 6);		// Client MAC address
	p += 6;
	memset(p, 0x00, 0x40);				// Server host name not given
	p += 0x4a;
	memset(p, 0x00, 0x80);				// Boot file name not given
	p += 0x80;
	*p++ = 0x63;
	*p++ = 0x82;
	*p++ = 0x53;
	*p++ = 0x63;						// Magic cookie (OK)

	/* Bootstrap protocol options fields */
	*p++ = 53;						// DHCP Msg type
	*p++ = 1;						//   length
	*p++ = 5;						//   type: Ack

	*p++ = 54;						// Server identifier
	*p++ = 4;						//   length
	p_int = (void*)p;
	*p_int++ = (tran.my_ip);		//   host ip address
	p = (void*)p_int;

	*p++ = 51;						// Lease time
	*p++ = 4;						//   length
	p_int = (void*)p;
	*p_int++ = 0xffffffff;			//   infinity
	p = (void*)p_int;

	*p++ = 1;						// Subnet mask
	*p++ = 4;						//   length
	p_int = (void*)p;
	*p_int++ = tran.subnet;			//   host subnet mask
	p = (void*)p_int;

	*p++ = 3;						// Router ip
	*p++ = 4;						//   length
	p_int = (void*)p;
	*p_int = get_netif_ip(LOCAL_ETH_DEVICE)&get_netif_mask(LOCAL_ETH_DEVICE) | 0x01000000;	//   host router address
#ifdef DUAL_LAN_NETWORK
if(!nf_get_custom_mode())
{
	if(eth >= 0)
		*p_int = get_netif_ip(HUB_ETH_DEVICE)&get_netif_mask(HUB_ETH_DEVICE) | 0x01000000;	//   host router address
}
#endif

	if(nf_get_running_mode())
		*p_int = get_netif_ip(HUB_ETH_DEVICE)&get_netif_mask(HUB_ETH_DEVICE) | 0x01000000;	//   host router address
	p_int++;
	p = (void*)p_int;

#if 0
	*p++ = 6;						// Domain name server ip
	*p++ = 4;						//   length
	p_int = (void*)p;
	*p_int++ = (tran.my_ip);		//   host ip address
	p = (void*)p_int;
#endif

	*p++ = 0xff;					// End option

	/* UDP checksum */
	udp.check = trans_check(IPPROTO_UDP, udph_p, sizeof(struct udphdr) + DATA_SIZE, s, d);
	memcpy((void*)udph_p, (void*)&udp, sizeof(struct udphdr));

	memset(&sll, 0x00, sizeof(sll));
	sll.sll_family   = PF_PACKET;
	sll.sll_protocol = htons(ETH_P_IP);
	sll.sll_ifindex  = if_nametoindex(LOCAL_ETH_DEVICE); // index of hub_eth
#ifdef DUAL_LAN_NETWORK
if(!nf_get_custom_mode())
{
	if(eth >= 0)
		sll.sll_ifindex  = if_nametoindex(HUB_ETH_DEVICE); // index of hub_eth
}
#endif

	if(nf_get_running_mode())
		sll.sll_ifindex  = if_nametoindex(HUB_ETH_DEVICE); // index of hub_eth

	sll.sll_hatype   = ARPHRD_ETHER;
	sll.sll_pkttype  = PACKET_BROADCAST;
	sll.sll_halen    = ETH_ALEN;
	/*MAC - begin*/
	sll.sll_addr[0]  = tran.cl_mac[0];
	sll.sll_addr[1]  = tran.cl_mac[1];
	sll.sll_addr[2]  = tran.cl_mac[2];
	sll.sll_addr[3]  = tran.cl_mac[3];
	sll.sll_addr[4]  = tran.cl_mac[4];
	sll.sll_addr[5]  = tran.cl_mac[5];
	/*MAC - end*/
	sll.sll_addr[6]  = 0x00;/*not used*/
	sll.sll_addr[7]  = 0x00;/*not used*/

	len = sizeof(struct ethhdr) + sizeof(struct iphdr) + sizeof(struct udphdr) + DATA_SIZE;
	if (init_send_sock() > 0)
	{
		len = sendto(send_sock, out_buf, len, 0, (struct sockaddr*)&sll, sizeof(sll));
		IPCAM_DBG(MAJOR, "DHCP ACK(%d)\n", len);

		if (len <= 0)
		{
			IPCAM_DBG(WARN, "DHCP ACK sendto failed\n");
			perror("sendto");
		}

		close(send_sock);
	}
	else
	{
		IPCAM_DBG(WARN, "DHCP ACK failed\n");
	}
}

static int check_if_valid_req(DHCP_TRANSACTION* tran)
{
	int i = 0;
	unsigned int req = 0;
	unsigned int h,s;
	dtable *discovery = NULL;

	IPCAM_DBG(MAJOR, "start\n");

	if(tran == NULL)
	{
		IPCAM_DBG(MINOR, "invalid(NULL transaction)\n");
		return 0;
	}
	req = tran->req_ip;

	discovery = get_dtable();
	if (discovery == NULL) { return 0; }

	h = get_host_info();
	s = get_host_netmask();
#ifdef DUAL_LAN_NETWORK
if(!nf_get_custom_mode())
{
	//if(tran->port_num >= 8)
    if(discovery[tran->port_num].layer == IPCAM_DISC_LAYER_VHUB)
		h = get_hub_info();
}
#endif
	if(nf_get_running_mode()) {
		printf("\e[33m [%s][%d] custom mode valide check! \e[0m\n", __func__, __LINE__);
		h = get_bridge_info();
		s = get_netif_mask(HUB_ETH_DEVICE);
	}
	if ((h&s) != (req&s)) { return 0; }
#if 0
	if ((((req&0xff000000)>>24) - 10) != tran->port_num) { return 0; }

	for(i = 0; i < AVAILABLE_MAX_CH; i++)
	{
		if (i == tran->port_num) { continue; }
		if (discovery[i].state != IPCAM_DISC_STATE_IPDONE && discovery[i].state != IPCAM_DISC_STATE_DONE) { continue; }
		if (discovery[i].ipaddr == req) { return 0; }
	}
#endif
	return 1;
}


