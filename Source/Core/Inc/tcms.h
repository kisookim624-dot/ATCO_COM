/*
 * tcms.h
 *
 *  Created on: 2022. 12. 20.
 *      Author: user
 */

#ifndef APPLICATION_USER_MLIB_TCMS_H_
#define APPLICATION_USER_MLIB_TCMS_H_

#include "project_def.h"

//	DDDDDnnn: Device ID, ?�치번호
#define IP_DEV_ETHL2SWITCH_1	  8U		// Ethernet L2 Switch#1	// "10.0.1.8"
#define IP_DEV_ETHL2SWITCH_2	  9U		// Ethernet L2 Switch#2	// "10.0.1.9"
#define IP_DEV_TCMS_LIU0		 16U		// TCMS LIU0	// "10.0.1.16"
#define IP_DEV_TCMS_LIU1		 17U		// TCMS LIU1	// "10.0.1.17"
#define IP_DEV_ATC1_1			136U		// #1 MEM B/D W5300 U13	// "10.0.1.136"
#define IP_DEV_ATC1_2			137U		// #1 MEM B/D W5300 U14	// "10.0.1.137"
#define IP_DEV_ATC2_1			138U		// #2 MEM B/D W5300 U13	// "10.0.1.138"
#define IP_DEV_ATC2_2			139U		// #2 MEM B/D W5300 U14	// "10.0.1.139"

#define TRDP_ETH_DATA_BUF_SIZE	2048U

typedef enum {
	TRDP_SOC_NUM_DHCP = 0U,	// DHCP
	TRDP_SOC_NUM_PD_OD,		// TRDP PD (Multicast) : Operation Data
	TRDP_SOC_NUM_PD_SD,		// TRDP PD (multicast) : Status Data
	TRDP_SOC_NUM_VDU_SD,	// VDU SD (MULTICAST)
	TRDP_SOC_NUM_MD,		// TRDP MD             : Trace Data, Self-test Data
#if (_USE_PING)
	TCMS_SOC_NUM_PING,		// Ping Test
#endif
#if (_USE_UDP_LOOPBACK)
	TCMS_SOC_NUM_UDP_TEST,	// UDP Test
#endif
#if (_USE_TCP_LOOPBACK)
	TCMS_SOC_NUM_TCP_TEST,	// TCP Test
#endif
	TRDP_SOC_NUM_CNT
} TRDP_SOC_NUM_E;
void trdp_ethernet_init(void);
extern void Tcms_Process(void);
extern void tcms_tx_proc(void);


#endif /* APPLICATION_USER_MLIB_TCMS_H_ */
