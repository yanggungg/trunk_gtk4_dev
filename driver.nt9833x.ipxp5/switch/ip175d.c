//#include <linux/netdevice.h>
//#include <linux/ioctl.h>
//#include <linux/etherdevice.h>
#include <sys/types.h>
#include <linux/mii.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "ip175d.h"

#define SIOCGMIIREG 0x8948
#define SIOCSMIIREG 0x8949

struct ifreq ifr;


int mdio_read(int skfd, int phyaddr, int regaddr)
{
	struct mii_ioctl_data *mii = (struct mii_ioctl_data*)&ifr.ifr_data;
	//    struct mii_ioctl_data mii;
	//    ifr.ifr_data=(char*)&mii.phy_id;
	mii->phy_id	= phyaddr;
	mii->reg_num= regaddr;
	if (ioctl(skfd, SIOCGMIIREG, &ifr) < 0) {
		fprintf(stderr, "SIOCGMIIREG on %s failed: %s\n", ifr.ifr_name,
				strerror(errno));
		return -1;
	}
	return mii->val_out;
}

void mdio_write(int skfd, int phyaddr, int regaddr, int value)
{
	struct mii_ioctl_data *mii = (struct mii_ioctl_data *)&ifr.ifr_data;
	//    struct mii_ioctl_data mii;
	//    ifr.ifr_data=(char*)&mii.phy_id;
	mii->phy_id	= phyaddr;
	mii->reg_num= regaddr;
	mii->val_in	= value;
	if (ioctl(skfd, SIOCSMIIREG, &ifr) < 0) {
		fprintf(stderr, "SIOCSMIIREG on %s failed: %s\n", ifr.ifr_name,
				strerror(errno));
	}
}

#define Write_Reg(phy,reg,val)	mdio_write(skfd,phy,reg,val)
#define Read_Reg(phy,reg)	mdio_read(skfd,phy,reg)

void case1_VOIP_setting(int skfd)
{
	Write_Reg(22,0 ,0x8000);//
	Write_Reg(21,3 ,0x9cf0);//
	Write_Reg(20,4 ,0xa000);////clear VLAN setting

	Write_Reg(22,0 ,0x08a3);//
	Write_Reg(22,5 ,0x0014);//
	Write_Reg(22,9 ,0x000a);//
	Write_Reg(22,10,0x0003);//
	Write_Reg(22,14,0x000a);//
	Write_Reg(22,15,0x0014);//
	Write_Reg(23,0 ,0x0321);//
	Write_Reg(23,8 ,0x0101);//
	Write_Reg(23,16,0x0220);//
}

void case2_NAT_setting(int skfd)
{
	Write_Reg(22,0 ,0x8000);//
	Write_Reg(21,3 ,0x8ef0);//
	Write_Reg(20,4 ,0xf000);////clear VLAN setting

	Write_Reg(20,13,0x0021);//
	Write_Reg(22,0 ,0x0cf3);//
	Write_Reg(22,4 ,0x0001);//

	Write_Reg(22,5 ,0x0002);//
	Write_Reg(22,8 ,0x0002);//
	Write_Reg(22,9 ,0x0001);//

	Write_Reg(22,10,0x0003);//
	Write_Reg(22,14,0x1001);//
	Write_Reg(22,15,0x2002);//
	Write_Reg(23,0 ,0x1221);//
}

// please modify protocol 0~3 to fit your case
void case_ACL_setting(int skfd)
{
	Write_Reg(25,0 ,0xff80);// enable CoS and User define priority
	Write_Reg(25,22,0x2fff);// enable all range[5:4]+ portocol[3:0] =1
	// both source and dest port take effecting [7:6]
	Write_Reg(25,11,0x00ff);// protocol-0~3 and range0~1 enable
	Write_Reg(25,12,22);	// protocol-0 set SSH   (port 22)
	Write_Reg(25,13,443);	// protocol-1 set HTTPs (port 443)
	Write_Reg(25,14,3389);	// protocol-2 set RDP   (port 3389)
	Write_Reg(25,15,6000);	// protocol-3 set XWIN  (port 6000)
	Write_Reg(25,16,23);	// range-0 set from 23
	Write_Reg(25,17,23);	// ranfe-0 set to   23  (only for TELNET)
	Write_Reg(25,18,5800);	// range-1 set from 5800
	Write_Reg(25,19,5800);	// range-1 set to   2500(only for VNC default)
	Write_Reg(25,20,0x0fff);// set protocol 0~3 and range 0~1 to queue3
}

void TagVLAN_Setting_sample(int skfd)
{	
	struct _VLAN_setting VLAN_setting;
	int i;

	memset(&VLAN_setting,0,sizeof(VLAN_setting));
	ifr.ifr_data=&VLAN_setting.cmd;
	VLAN_setting.cmd |= CMD_WRITE;	//bit4=1 --> Write
	VLAN_setting.cmd |= VLAN_CMD_TBASE;	//bit0=1 --> TagBase
	VLAN_setting.vmode |= VLAN_CMD_TBASE;	//0 --> PortBase  !0--> TagBase
	for(i=0;i<16;i++)
	{
		VLAN_setting.VLAN_entry[i].valid=1;
		VLAN_setting.VLAN_entry[i].VID=i+1;		//1~4093
		VLAN_setting.VLAN_entry[i].FID=2;
		VLAN_setting.VLAN_entry[i].member=0x3f;	// set port 5~0
		VLAN_setting.VLAN_entry[i].AddTag=0x3f;	// set all port AddTag
		VLAN_setting.VLAN_entry[i].RmvTag=0x00;	// set no port RmvTag
		if(i>5){continue;}	// only 6 PVID works (one PVID for each port)
		VLAN_setting.PVID[i]=i+1;	//1~4093
	}
	if (ioctl(skfd, SIOCVLAN, &ifr) < 0)
	{ printf("No Support TVLAN..."); }

}


void PortBaseVLAN_Setting_sample(int skfd, unsigned char *member)
{	
	struct _VLAN_setting VLAN_setting;
	int i;

	memset(&VLAN_setting,0,sizeof(VLAN_setting));

	ifr.ifr_data=&VLAN_setting.cmd;
	VLAN_setting.cmd |= CMD_READ;	
	if (ioctl(skfd, SIOCVLAN, &ifr) < 0)
	{ 
		printf("No Support PVLAN..."); 
		return ;
	}
	
	VLAN_setting.cmd |= CMD_WRITE;	//bit4=1 --> Write
	VLAN_setting.vmode = VLAN_MODE_ALL_PBASE;

	for(i=0;i<PBASE_VLAN_NUM;i++)
	{
		VLAN_setting.VLAN_entry[i].member=member[i];	// set port 5~0
	}
	if (ioctl(skfd, SIOCVLAN, &ifr) < 0)
	{ printf("No Support PVLAN..."); }

}

void VLAN_QoS_Setting_sample(int skfd)
{
	struct _VLAN_setting vlan;
	struct _QoS_setting qos;
	int i=0;

	memset(&qos,0,sizeof(qos));
	ifr.ifr_data=&qos.cmd;
	qos.cmd |= CMD_WRITE;
	qos.enable = 1;
	qos.mode = QoS_MODE_WRR;
	qos.queue_weight[0] = 1;
	qos.queue_weight[1] = 2;
	qos.queue_weight[2] = 4;
	qos.queue_weight[3] = 8;

	qos.priority_class |= QoS_CLASS_ACL_ENABLE;

	if (ioctl(skfd, SIOCQOS, &ifr) < 0)
	{ printf("No Support QoS..."); }

	memset(&vlan,0,sizeof(vlan));
	ifr.ifr_data=&vlan.cmd;
	vlan.cmd |= CMD_WRITE;

	vlan.vmode = 0x3f;//Set P0 ~ P5 tag-based VLAN
	vlan.cmode = 0x3f;//Set P0 ~ P5 classified by PVID

	for(i=1;i<=4;i++){
		vlan.PVID[i] = i;
	}
	for(i=0;i<4;i++){
		vlan.VLAN_entry[i].valid = 1;
		vlan.VLAN_entry[i].qos_enable = 1;
		vlan.VLAN_entry[i].queue = i;
	}

	if (ioctl(skfd, SIOCVLAN, &ifr) < 0)
	{ printf("No Support VLAN..."); }
}

void QoS_Setting_sample(int skfd)
{	struct _QoS_setting QoS_setting;
	int i;

	memset(&QoS_setting,0,sizeof(QoS_setting));
	ifr.ifr_data=&QoS_setting.cmd;
	QoS_setting.cmd |= CMD_WRITE;	//bit4=1 --> Write

	//fill value///////////////////////////
	QoS_setting.enable	=1;				//enable QoS function
	QoS_setting.mode	=QoS_MODE_WRR;	//set QoS mode as High priority first

	QoS_setting.queue_weight[0]=1;		//q0 = 1 packet
	QoS_setting.queue_weight[1]=3;		//q1 = 3 packet
	QoS_setting.queue_weight[2]=7;		//q2 = 7 packet
	QoS_setting.queue_weight[3]=15;		//q3 = 15 packet


	QoS_setting.type=QoS_TYPE_SOURCEnDEST;	// mode = SA+DA

	for(i=0;i<MAX_PROTOCOL_NUM;i++)
	{	QoS_setting.protocol[i].enable=1;	//enable =1

		QoS_setting.protocol[i].port=0x1234+i; //port=0x1234~0x1237

		QoS_setting.protocol[i].queue=i;	// queue=0~3
	}

	for(i=0;i<MAX_RANGE_NUM;i++)
	{	QoS_setting.range[i].enable =1;

		QoS_setting.range[i].s_port=0x5678+i;
		QoS_setting.range[i].e_port=0xabcd+i;

		QoS_setting.range[i].queue=i;
	}
	//end of fill value//////////////////////////////
	if (ioctl(skfd, SIOCQOS, &ifr) < 0)
	{ printf("No Support QoS..."); }
}

void Mirror_Setting_sample(int skfd)
{	struct _Mirror_setting Mirror_setting;
	memset(&Mirror_setting,0,sizeof(Mirror_setting));
	ifr.ifr_data=&Mirror_setting.cmd;
	Mirror_setting.cmd |= CMD_WRITE;	//bit4=1 --> Write
	//fill value///////////////////////////
	Mirror_setting.enable=1;	//0:disable !0:enable

	Mirror_setting.mode = MIRROR_MODE_TXnRX;
	//MODE_TX:just mirror tx port
	//MODE_RX:just mirror rx port
	//MODE_TX2RX: mirror tx+rx port, and TX/RX port must be different
	//MODE_TXnRX: mirror tx+rx port, and TX/RX port must be the same

	Mirror_setting.tx_from=0;
	Mirror_setting.rx_from=2;

	Mirror_setting.to=5;		//capture p0's TX and p2's Rx to p5(CPU)
	//end of fill value//////////////////////////////
	if (ioctl(skfd, SIOCMIRROR, &ifr) < 0)
	{ printf("No Support Mirror..."); }
}

void Datarate_Setting_sample(int skfd)
{	struct _Datarate_setting Datarate_setting;
	int i;
	memset(&Datarate_setting,0,sizeof(Datarate_setting));
	ifr.ifr_data=&Datarate_setting.cmd;
	Datarate_setting.cmd |= CMD_WRITE;	//bit4=1 --> Write
	//fill value///////////////////////////
	for(i=0;i<MAX_PORT_NUM;i++)
	{	Datarate_setting.tx_rate[i]= 100*i;
		Datarate_setting.rx_rate[i]= 150*i;
	}
	//end of fill value//////////////////////////////
	if (ioctl(skfd, SIOCDATARATE, &ifr) < 0)
	{ printf("No Support Datarate..."); }
}

void CoS_Setting_sample(int skfd)
{
	struct _QoS_setting qos;
	int i;
	memset(&qos,0,sizeof(qos));
	ifr.ifr_data = &qos.cmd;
	qos.cmd = CMD_READ;
	if (ioctl(skfd, SIOCQOS, &ifr) < 0)
	{ printf("No Support QoS..."); }
	qos.cmd = CMD_WRITE;
	qos.enable = 1;

	/* Enable CoS for all ports */
	qos.pri_cos_enable = QoS_CLASS_COS_ALL_ENABLE;

	/* Set All DSCP/ToS option to Queue 1 */
	for(i=0;i<MAX_COS_PRI_NUM;i++){
		qos.cos_queue[i] = QoS_QUEUE_1;
	}

	if (ioctl(skfd, SIOCQOS, &ifr) < 0)
	{ printf("No Support QoS..."); }

}


void LUT_UNICAST_Setting_sample(int skfd, unsigned char mac_info[7])
{
	struct _LUT_setting lut_set;

	memset(&lut_set,0,sizeof(lut_set));
	ifr.ifr_data = &lut_set.lut_mode;

	lut_set.lut_mode = LUT_2K;
	lut_set.lut_entry.type = LUT_MAC_UNICAST;

	lut_set.cmd |= CMD_WRITE;
#if 0
	lut_set.lut_entry.entry = 2;
	lut_set.lut_entry.valid = 1;//set 1 for static entry
	lut_set.lut_entry.fid = 6;
	lut_set.lut_entry.pri_function = MAC_LUT_PRI_BOTH;
	lut_set.lut_entry.filter_function = 0;
	lut_set.lut_entry.queue = 3;
#endif
	lut_set.lut_entry.phy_port = mac_info[0];
	lut_set.lut_entry.age = 3;
	lut_set.lut_entry.MAC[0] = mac_info[1];
	lut_set.lut_entry.MAC[1] = mac_info[2];
	lut_set.lut_entry.MAC[2] = mac_info[3];
	lut_set.lut_entry.MAC[3] = mac_info[4];
	lut_set.lut_entry.MAC[4] = mac_info[5];
	lut_set.lut_entry.MAC[5] = mac_info[6];

	if (ioctl(skfd, SIOCLUT, &ifr) < 0)
	{ printf("No Support MAC LUT..."); }
}

void HWIGMP_Setting_sample(int skfd)
{
	struct _IGMP_setting *igmp;
	int i;

	igmp=malloc(sizeof(struct _IGMP_setting));
	memset(igmp,0,sizeof(struct _IGMP_setting));

	ifr.ifr_data=(void *)igmp;
	igmp->cmd=CMD_WRITE;
	igmp->func=0x6ff;
	igmp->router_port=0;//set port0 as router port.
	igmp->rp_timeout=((u16)0x1<<6)|((u16)0x64<<8);//set router port timeout scale=200 sec
	igmp->group_timeout=((u16)0x0)|((u16)0x64<<8);//set group port timeout scale=100 sec
	if (ioctl(skfd, SIOCHWIGMP, &ifr) < 0)
	{ printf("No Support HWIGMP..."); }
}

void LUT_IGMP_Setting_sample(int skfd)
{
	struct _LUT_setting lut_set;

	memset(&lut_set,0,sizeof(lut_set));
	ifr.ifr_data = &lut_set.cmd;

	lut_set.lut_mode = LUT_1K_1K;
	lut_set.lut_entry.type = LUT_MAC_MULTICAST;

	lut_set.cmd |= CMD_WRITE;

	lut_set.lut_entry.entry = 2;

	lut_set.lut_entry.fid=6;
	lut_set.lut_entry.valid=1;//set 1 for valid mcast igmp entry
	lut_set.lut_entry.phy_port=0x3;//set port 0& port1 as member
	lut_set.lut_entry.timeout[0]=7;//set port 0 timeout=6/7*timeout scale
	lut_set.lut_entry.timeout[1]=3;//set port 1 timeout=2/7*timeout scale
	lut_set.lut_entry.MAC[0] = 0x01;
	lut_set.lut_entry.MAC[1] = 0x00;
	lut_set.lut_entry.MAC[2] = 0x5E;//Multicast Control MAC
	lut_set.lut_entry.MAC[3] = 0x56;
	lut_set.lut_entry.MAC[4] = 0x78;
	lut_set.lut_entry.MAC[5] = 0x9a;//Multicast IP(right most bits0-23)=0x56789a

	if (ioctl(skfd, SIOCLUT, &ifr) < 0)
	{ printf("No Support MAC LUT..."); }
}


void ACL_IP_Setting_sample(int skfd)
{
	struct _QoS_setting qos;
	struct _ACL_setting acl;

	/* First Enable ACL QoS */
	memset(&qos,0,sizeof(qos));
	ifr.ifr_data = &qos.cmd;
	qos.cmd = CMD_READ;
	if (ioctl(skfd, SIOCQOS, &ifr) < 0)
	{ printf("No Support QoS..."); }
	qos.cmd = CMD_WRITE;
	qos.priority_class |= QoS_CLASS_ACL_ENABLE;
	if (ioctl(skfd, SIOCQOS, &ifr) < 0)
	{ printf("No Support QoS..."); }

	/* Then Set ACL Entries */
	memset(&acl,0,sizeof(acl));
	ifr.ifr_data = &acl.cmd;
	acl.cmd = CMD_WRITE;
	acl.function = ACL_FUNC_MULTIFIELD;

	acl.acl_mf_entry[0].valid = 1;
	acl.acl_mf_entry[0].index = 0;
	acl.acl_mf_entry[0].action = ACL_ACTION_QUEUE_SET;
	acl.acl_mf_entry[0].function = ACL_FILTER_IP_ADDRESS_ENABLE;
	acl.acl_mf_entry[0].ip_mac_type = ACL_FILTER_IP_SINGAL_SOURCE;
	acl.acl_mf_entry[0].sip[0] = 140;
	acl.acl_mf_entry[0].sip[1] = 113;
	acl.acl_mf_entry[0].sip[2] = 2;
	acl.acl_mf_entry[0].sip[3] = 1;
	acl.acl_mf_entry[0].queue = ACL_QOS_QUEUE2;

	if (ioctl(skfd, SIOCACL, &ifr) < 0)
	{ printf("No Support ACL..."); }
}

void ACL_PHY_PORT_Setting_sample(int skfd)
{
	struct _ACL_setting acl;
	int i;

	memset(&acl,0,sizeof(acl));
	ifr.ifr_data = &acl.cmd;
	acl.cmd = CMD_WRITE;
	acl.function = ACL_FUNC_PHYPORT;

	for(i=0;i<6;i++){
		acl.port_state[i] = 0x3;/*Enable forwarding & learning for each port.*/
	}

	if (ioctl(skfd, SIOCACL, &ifr) < 0)
	{ printf("No Support ACL..."); }
}

void ACL_LOGIC_PORT_Setting_sample(int skfd)
{
	struct _ACL_setting acl;
	int i;

	memset(&acl,0,sizeof(acl));
	ifr.ifr_data = &acl.cmd;
	acl.cmd = CMD_WRITE;
	acl.function = ACL_FUNC_LOGICPORT;

	/*Filter either source or destination logical port*/
	acl.type = ACL_TYPE_SOURCEnDEST;
	/* Drop packets which hits predefined protocol 1
	 * or user-defined range 0*/
	acl.lp_drop = ACL_LP_USER0_DROP | ACL_LP_PREDEF1_DROP;
	/* Set FTP,SSH,HTTP,TELNET ports */
	acl.protocol[0].enable = 1;
	acl.protocol[0].port = 22;
	acl.protocol[1].enable = 1;
	acl.protocol[1].port = 21;
	acl.protocol[2].enable = 1;
	acl.protocol[2].port = 80;
	acl.protocol[3].enable = 1;
	acl.protocol[3].port = 23;
	/* Set 2 ranges 0~1023 & 3000~4000 */
	acl.range[0].enable = 1;
	acl.range[0].s_port = 0;
	acl.range[0].e_port = 1023;
	acl.range[1].enable = 1;
	acl.range[1].s_port = 3000;
	acl.range[1].e_port = 4000;

	if (ioctl(skfd, SIOCACL, &ifr) < 0)
	{ printf("No Support ACL..."); }
}

void ACL_MF_PHY_PORT_Setting_sample(int skfd)
{
	struct _ACL_setting acl;
	int i;

	memset(&acl,0,sizeof(acl));
	ifr.ifr_data = &acl.cmd;
	acl.cmd = CMD_WRITE;
	acl.function = ACL_FUNC_MULTIFIELD;

	acl.acl_mf_entry[0].valid = 1;
	acl.acl_mf_entry[0].index = 0;
	/* Drop packets from port0 or port3.*/
	acl.acl_mf_entry[0].action = ACL_ACTION_DROP;
	acl.acl_mf_entry[0].function = ACL_FILTER_PHYPORT_ENABLE;
	acl.acl_mf_entry[0].port_num = ACL_PHY_PORT0_ENABLE | ACL_PHY_PORT3_ENABLE;

	if (ioctl(skfd, SIOCACL, &ifr) < 0)
	{ printf("No Support ACL..."); }
}

void ACL_MF_Rate_Control_Setting_sample(int skfd)
{
	struct _ACL_setting acl;
	int i;

	memset(&acl,0,sizeof(acl));
	ifr.ifr_data = &acl.cmd;
	acl.cmd = CMD_WRITE;
	acl.function = ACL_FUNC_MULTIFIELD;

	acl.acl_mf_entry[0].valid = 1;
	acl.acl_mf_entry[0].index = 0;
	acl.acl_mf_entry[0].function = ACL_FILTER_PHYPORT_ENABLE;
	acl.acl_mf_entry[0].port_num = ACL_PHY_PORT0_ENABLE | ACL_PHY_PORT3_ENABLE;
	acl.acl_mf_entry[0].action = ACL_ACTION_RATE_CONTROL;
	acl.acl_mf_entry[0].rate = 250;/*Set Bandwidth to 2Mbps(250KBps) for port0 & port3*/

	if (ioctl(skfd, SIOCACL, &ifr) < 0)
	{ printf("No Support ACL..."); }
}

void ACL_MF_Monitor_Traffic_Setting_sample(int skfd)
{
	struct _ACL_setting acl;
	int i;

	memset(&acl,0,sizeof(acl));
	ifr.ifr_data = &acl.cmd;
	acl.cmd = CMD_WRITE;
	acl.function = ACL_FUNC_MULTIFIELD;
	/* Set the Multi-Field Entry first */
	acl.acl_mf_entry[0].index = 0;
	acl.acl_mf_entry[0].valid = 1;
	/* Set action Forward without QoS*/
	acl.acl_mf_entry[0].action = ACL_ACTION_FORWARD;
	/* Forward Port 0 */
	acl.acl_mf_entry[0].port_num = ACL_PHY_PORT0_ENABLE;
	if (ioctl(skfd, SIOCACL, &ifr) < 0)
	{ printf("No Support ACL..."); }

	/* The following code is an example to monitor RX count
	 * for port 0. You may use another function to implement
	 * the monitoring.
	 */
	memset(&acl,0,sizeof(acl));
	acl.cmd = CMD_WRITE;
	acl.function = ACL_FUNC_MULTIFIELD;
	/* Entry 0 is what we set before - RX forwarding for physical port 0 */
	acl.acl_mf_entry[0].index = 0;
	/* Monitor Traffic according to Entry 0*/
	acl.acl_mf_entry[0].action = ACL_ACTION_MONITOR_RATE;

	if (ioctl(skfd, SIOCACL, &ifr) < 0)
	{ printf("No Support ACL..."); }
	/* after calling the io control, we can read the counter value from
	 * variable traffic_count
	 */
	printf("The traffic count = %d\n",acl.acl_mf_entry[0].traffic_count);
}

void ACL_MF_MAC_Setting_sample(int skfd)
{
	struct _ACL_setting acl;
	int i;

	memset(&acl,0,sizeof(acl));
	ifr.ifr_data = &acl.cmd;
	acl.cmd = CMD_WRITE;
	acl.function = ACL_FUNC_MULTIFIELD;

	/* Drop packets which source MAC = 00:11:22:33:44:55 */
	acl.acl_mf_entry[0].valid = 1;
	acl.acl_mf_entry[0].index = 0;
	acl.acl_mf_entry[0].action = ACL_ACTION_DROP;

	acl.acl_mf_entry[0].function = ACL_FILTER_MAC_ENABLE;
	acl.acl_mf_entry[0].ip_mac_type = ACL_FILTER_MAC_SMAC_ENABLE;
	acl.acl_mf_entry[0].sMAC[0] = 0x00;
	acl.acl_mf_entry[0].sMAC[1] = 0x11;
	acl.acl_mf_entry[0].sMAC[2] = 0x22;
	acl.acl_mf_entry[0].sMAC[3] = 0x33;
	acl.acl_mf_entry[0].sMAC[4] = 0x44;
	acl.acl_mf_entry[0].sMAC[5] = 0x55;

	if (ioctl(skfd, SIOCACL, &ifr) < 0)
	{ printf("No Support ACL..."); }
}

void ACL_MF_EtherType_Setting_sample(int skfd)
{
	struct _ACL_setting acl;
	int i;

	memset(&acl,0,sizeof(acl));
	ifr.ifr_data = &acl.cmd;
	acl.cmd = CMD_WRITE;
	acl.function = ACL_FUNC_MULTIFIELD;

	/* Drop IPv6 packets(Ethernet Type = 0x86dd */
	acl.acl_mf_entry[0].valid = 1;
	acl.acl_mf_entry[0].index = 0;
	acl.acl_mf_entry[0].action = ACL_ACTION_DROP;

	acl.acl_mf_entry[0].function = ACL_FILTER_ETHTYPE_ENABLE;
	acl.acl_mf_entry[0].ether_type = 0x86dd;

	if (ioctl(skfd, SIOCACL, &ifr) < 0)
	{ printf("No Support ACL..."); }
}

void ACL_MF_IP_Protocol_Setting_sample(int skfd)
{
	struct _ACL_setting acl;
	int i;

	memset(&acl,0,sizeof(acl));
	ifr.ifr_data = &acl.cmd;
	acl.cmd = CMD_WRITE;
	acl.function = ACL_FUNC_MULTIFIELD;

	/* Drop all ICMP packets(IP protocol# = 1) */
	acl.acl_mf_entry[0].valid = 1;
	acl.acl_mf_entry[0].index = 0;
	acl.acl_mf_entry[0].action = ACL_ACTION_DROP;

	acl.acl_mf_entry[0].function = ACL_FILTER_IP_PROTOCOL_ENABLE;
	acl.acl_mf_entry[0].ip_protocol = 1;

	if (ioctl(skfd, SIOCACL, &ifr) < 0)
	{ printf("No Support ACL..."); }
}

void ACL_MF_CoS_Setting_sample(int skfd)
{
	struct _ACL_setting acl;
	int i;

	memset(&acl,0,sizeof(acl));
	ifr.ifr_data = &acl.cmd;
	acl.cmd = CMD_WRITE;
	acl.function = ACL_FUNC_MULTIFIELD;

	/* Drop packets with CoS field = 0x1*/
	acl.acl_mf_entry[0].valid = 1;
	acl.acl_mf_entry[0].index = 0;
	acl.acl_mf_entry[0].action = ACL_ACTION_DROP;

	acl.acl_mf_entry[0].function = ACL_FILTER_COS_ENABLE;
	acl.acl_mf_entry[0].cos_type = 0x1;

	if (ioctl(skfd, SIOCACL, &ifr) < 0)
	{ printf("No Support ACL..."); }
}

void ACL_MF_Logical_Port_Setting_sample(int skfd)
{
	struct _ACL_setting acl;
	int i;

	memset(&acl,0,sizeof(acl));
	ifr.ifr_data = &acl.cmd;
	acl.cmd = CMD_WRITE;
	acl.function = ACL_FUNC_MULTIFIELD;

	/* Drop Packets which Source Port = 21(TCP) & Destination Port = 80(TCP)*/
	acl.acl_mf_entry[0].valid = 1;
	acl.acl_mf_entry[0].index = 0;
	acl.acl_mf_entry[0].action = ACL_ACTION_DROP;

	acl.acl_mf_entry[0].function = ACL_FILTER_LOGICAL_PORT_ENABLE;
	acl.acl_mf_entry[0].logical_port_protocol = ACL_FILTER_LP_STCP_DTCP;
	acl.acl_mf_entry[0].s_port = 21;
	acl.acl_mf_entry[0].e_port = 80;

	if (ioctl(skfd, SIOCACL, &ifr) < 0)
	{ printf("No Support ACL..."); }
}


void dump_reg_table(int skfd)
{	
	int i,j;
	unsigned int Reg_Val;
	for(i=20;i<32;i++)
	{	printf("\n");
		for(j=0;j<32;j++)
		{	Reg_Val=Read_Reg(i,j);
			if(!(j%4)){printf("\n");}
			printf("[%02d][%02d]:%04x ",i,j,Reg_Val);
		}
	}

}
void clear_reg_table(int skfd)
{	
	int i,j;
	for(i=20;i<32;i++)
	{	for(j=0;j<32;j++){Write_Reg(i,j,0x0);}	}
}

void get_port_mac(int skfd)
{
	unsigned char mac_addr[5][6]={0,};
	int i,j;

	ifr.ifr_data=mac_addr;

	if (ioctl(skfd, SIOCLUTGET, &ifr) < 0)
	{ 
		printf("ioctl error [%s]\n", __FUNCTION__); 
	}
	else
	{
		for(i=0; i<5; i++)
		{
			printf("[%d] [", i);
			for(j=0; j<6; j++)
				printf("%02x:", mac_addr[i][j]);
			printf("\b]\n");
		}
	}
}

unsigned char get_port_no(int skfd, unsigned char *mac_info)
{
	ifr.ifr_data=mac_info;

	if (ioctl(skfd, SIOCLUTPORT, &ifr) < 0)
	{ 
		printf("ioctl error [%s]\n", __FUNCTION__);
		return 0xff;
	}
	else
	{
		return mac_info[0]-1;
	}
}

int main(int argc, char** argv)
{
	char name[]="ip175d";// driver name
	int sockfd;
	unsigned int Reg_Val,i, phyaddr;

	unsigned char mac_info[7] = {0,};
	unsigned short data=0;
	//printf("\nsample program![%d]\n",argc);

	sockfd = socket(AF_INET,SOCK_DGRAM,0);
	if(sockfd < 0)
	{	
		printf("\nsockfd = [%d]",sockfd);
	}
	strncpy(ifr.ifr_name,name,IFNAMSIZ-1);

	//data = mdio_read(sockfd, 20, 0);
	//printf("chip id [0x%04x]\n", data);

	if(argc<2)
		goto error_print;

	if(strcmp(argv[1], "rd") == 0)
	{
		if(argc<4)
			goto error_print;
		phyaddr = strtoul(argv[2], NULL, 0);
		Reg_Val = strtoul(argv[3], NULL, 0);
		data = mdio_read(sockfd, phyaddr, Reg_Val);
		printf("[0x%04x]\n", data);
	}
	else if(strcmp(argv[1], "wr") == 0)
	{
		if(argc<5)
			goto error_print;
		phyaddr = strtoul(argv[2], NULL, 0);
		Reg_Val = strtoul(argv[3], NULL, 0);
		data = strtoul(argv[4], NULL, 16);
		mdio_write(sockfd, phyaddr, Reg_Val, data);
	}
	else if(strcmp(argv[1], "age") == 0)
	{
		if(argc<3)
			goto error_print;
		data = strtoul(argv[2], NULL, 0);
		data |= 0x20; // Set time unit to seconds
		mdio_write(sockfd, PHY20,AGING_TIME,data);
	}
	else if(strcmp(argv[1], "link") == 0)
	{
		for(i=0;i<5;i++)
		{
			printf("PORT[%d] [%d]\n", i, (mdio_read(sockfd, i ,1) & 0x4)>>2);
		}
	}
	else if(strcmp(argv[1], "mac") == 0)
	{
		get_port_mac(sockfd);
	}
	else if(strcmp(argv[1], "pmac") == 0)
	{
		if(argc<8)
			goto error_print;

		mac_info[1] = (unsigned char)strtoul(argv[2], NULL, 16);
		mac_info[2] = (unsigned char)strtoul(argv[3], NULL, 16);
		mac_info[3] = (unsigned char)strtoul(argv[4], NULL, 16);
		mac_info[4] = (unsigned char)strtoul(argv[5], NULL, 16);
		mac_info[5] = (unsigned char)strtoul(argv[6], NULL, 16);
		mac_info[6] = (unsigned char)strtoul(argv[7], NULL, 16);

		get_port_no(sockfd, mac_info);
		printf("PORT[%d] MAC[%02x:%02x:%02x:%02x:%02x:%02x]\n"
				,mac_info[0]-1,mac_info[1],mac_info[2],mac_info[3],mac_info[4],mac_info[5],mac_info[6]);
	}
	else if(strcmp(argv[1], "lmac") == 0)
	{
		if(argc<9)
			goto error_print;
		mac_info[0] = strtoul(argv[2], NULL, 0)+1;
		mac_info[1] = strtoul(argv[3], NULL, 16);
		mac_info[2] = strtoul(argv[4], NULL, 16);
		mac_info[3] = strtoul(argv[5], NULL, 16);
		mac_info[4] = strtoul(argv[6], NULL, 16);
		mac_info[5] = strtoul(argv[7], NULL, 16);
		mac_info[6] = strtoul(argv[8], NULL, 16);
		LUT_UNICAST_Setting_sample(sockfd, mac_info);
	}	
	else if(strcmp(argv[1], "vlan") == 0)
	{
		unsigned char member[6]={0,};
		if(argc < 3)
			goto error_print;

		i = (unsigned char)strtoul(argv[2], NULL, 16);

		switch(i)
		{
			case 0:
				printf("Set vlan OPEN MODE\n");
				member[0] = 0x3f; 	
				member[1] = 0x3f; 	
				member[2] = 0x3f; 	
				member[3] = 0x3f; 	
				member[4] = 0x3f; 	
				member[5] = 0x3f; 	
				break;
			case 1:
				printf("Set vlan CCTV MODE\n");
				member[0] = 0x21; 	
				member[1] = 0x22; 	
				member[2] = 0x24; 	
				member[3] = 0x28; 	
				member[4] = 0x30; 	
				member[5] = 0x3f; 	
				break;
			default:
				printf("Set vlan default OPEN MODE\n");
				member[0] = 0x3f; 	
				member[1] = 0x3f; 	
				member[2] = 0x3f; 	
				member[3] = 0x3f; 	
				member[4] = 0x3f; 	
				member[5] = 0x3f; 	
				break;
		}
		PortBaseVLAN_Setting_sample(sockfd, member);
	}
	else
	{
		goto error_print;
	}
	//	if (ioctl(sockfd, SIOCSMIIREG, &ifr) < 0)
	//	{
	//		printf("SIOCSMIIREG on %s failed: %s\n", ifr.ifr_name,
	//		strerror(errno));
	//	}

	//	clear_reg_table(sockfd);

	//Do VPIO setting
	//	case1_VOIP_setting(sockfd);

	//Do NAT setting
	//	case2_NAT_setting(sockfd);

	//Do ACL setting
	//	case_ACL_setting(sockfd);

	//Do HWIGMP setting
	//	HWIGMP_Setting_sample(sockfd);
	//	or
	//	ioctl(sockfd, SIOCHWIGMP, &ifr);

	//VLAN setting
	//	PortBaseVLAN_Setting_sample(sockfd);
	//	TagVLAN_Setting_sample(sockfd);

	//QoS setting
	//	QoS_Setting_sample(sockfd);

	//Mirror setting
	//	Mirror_Setting_sample(sockfd);

	//Datarate setting
	//	Datarate_Setting_sample(sockfd);

	//MAC_LUT setting( MAC QoS setting)

	//ACL IP QoS setting
	//ACL_IP_Setting_sample(sockfd);

	//ToS/DSCP QoS setting
	//CoS_Setting_sample(sockfd);

	//dump_reg_table(sockfd);
	//
	close(sockfd);
	return 0;

error_print:
	printf("usage : \n");
	printf(" rd [phyaddr] [regaddr]\n");
	printf(" wr [phyaddr] [regaddr] [data]\n");
	printf(" age [sec]\n");
	printf(" mac\n");
	printf(" lmac [port] [xx] [xx] [xx] [xx] [xx] [xx]\n");
	printf(" pmac [xx] [xx] [xx] [xx] [xx] [xx]\n");
	printf(" link\n");
	printf(" vlan 0 or 1 (0 : open mode, 1 : cctv mode)\n");
	close(sockfd);
	return -1;
}
