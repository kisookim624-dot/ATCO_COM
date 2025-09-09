/*
 * ethernet.h
 *
 *  Created on: 2022. 12. 19.
 *      Author: user
 */

#ifndef APPLICATION_USER_MLIB_ETHERNET_H_
#define APPLICATION_USER_MLIB_ETHERNET_H_
/* Includes ------------------------------------------------------------------*/
#include "MW_wizchip_conf.h"
#include "MW_socket.h"
#include "cmsis_os2.h"
/* Includes end------------------------------------------------------------------*/

#ifdef ALWAYSLOG_RQ_NUM_500
#define MAX_ETH_WRITE_SIZE	(1024U * 64U) //+3
#else
#define MAX_ETH_WRITE_SIZE	(1024U * 8U) //+3
#endif
#define MAX_ETH_READ_SIZE	MAX_ETH_WRITE_SIZE

enum {
	NET_INFO_IDX_W5300_U13 = 0,
	NET_INFO_IDX_W5300_U14,
	NET_INFO_IDX_W5300_U15,
	NET_INFO_IDX_W5300_CNT,
};

#define NET_INFO_IDX_1_TCMS		NET_INFO_IDX_W5300_U13
#define NET_INFO_IDX_2_TCMS		NET_INFO_IDX_W5300_U14
#define NET_INFO_IDX_3_DGNS		NET_INFO_IDX_W5300_U15

#define W5300_ID_U13		13u
#define W5300_ID_U14		14u
#define W5300_ID_U15		15u
#define W5300_ID_1_TCMS		W5300_ID_U13
#define W5300_ID_2_TCMS		W5300_ID_U14
#define W5300_ID_3_DGNS		W5300_ID_U15
#define W5300_ID_STR(id)	(	\
		((id) == W5300_ID_U13)?	"U13":			\
		((id) == W5300_ID_U14)?	"U14":			\
		((id) == W5300_ID_U15)?	"U15":"UNKNOWN"	\
)


#define HOST_NAME_1_TCMS		"WIZnet-U13\0" // "WIZnet\U13"
#define HOST_NAME_2_TCMS		"WIZnet-U14\0" // "WIZnet\U14"

/* Ethernet Communication UDP Multicast Setting */
#define ETH_COM_TYPE	1	/* 0: TCP/IP, 1: UDP */
#define UDP_MULTICAST	0	/* 1: Multicast Setting */

/* Dgns Interface Define Definitaion */
#define DGNS_CPU_LOG	4
#define DGNS_CPU_LOC_A	(0x00)
#define DGNS_CPU_LOC_B	(0x01)

typedef struct
{
	//	W5300 REGISTER
	uint16_t	mr_reg;
	uint8_t		status;
	uint16_t	recv_size;
	uint8_t*	p_rx_buff;
	uint8_t*	p_tx_buff;
#if (_TRDP_OF_OTHER_CAR)
	uint8_t		dest_ip[4];
	uint16_t	dest_port;
#endif
	//	DEBUG
	uint32_t	rx_recv_cnt;
	uint16_t	rx_busy_cnt;
	uint16_t	rx_data_err_cnt;
} W5300_SOCKET_INFO_T;

//__packed
typedef struct
{
	//	W5300 REGISTER
	uint16_t			mr_reg;
	u8					rx_mem_size[MAX_SOCK_NUM];	// MW_sysinit()
	u8					tx_mem_size[MAX_SOCK_NUM];	// MW_sysinit()
	//
	W5300_SOCKET_INFO_T	socket[MAX_SOCK_NUM];
} W5300_INFO_T;

// __packed
typedef struct
{
	W5300_INFO_T	w5300;
	uint8_t			w5300_id;
	uint32_t		io_base_addr;		// FMC IO address for Wiznet chip
	unsigned int			run_user_applications;	// dhcp ?ÑÏèÜÎ£?? ??true????Ï¢éÎü©??
	uint8_t			my_dhcp_retry;
	uint8_t			static_ip_set;
	wiz_NetInfo*	p_wiznet;
	//DHCP_INFO_T		dhcp;
	SOCKET_INFO_T	socket;
	//
	uint8_t*		p_rx_buffer[MAX_SOCK_NUM];
	uint8_t*		p_tx_buffer[MAX_SOCK_NUM];

#if (_TRDP_MD_PACKET_FRGMENTATION)
	uint8_t			trdp_tcms_md_header_received;
	uint8_t			trdp_tcms_md_header_checked;
#endif
} NET_INFO_T;
#define SET_MULTICAST_IP_ATC_SD(ip)			{(ip)[0]=192U; (ip)[1]=168U; (ip)[2]=122U; (ip)[3]=200U;}
#define SET_MULTICAST1_IP_ATC_SD(ip)		{(ip)[0]=192U; (ip)[1]=168U; (ip)[2]=122U; (ip)[3]=203U;}
#define SET_MULTICAST2_IP_ATC_SD(ip)		{(ip)[0]=192U; (ip)[1]=168U; (ip)[2]=122U; (ip)[3]=204U;}

#define W5300_UDP_HEADER_SIZE		(sizeof(W5300_UDP_HEADER_T))
#define TRDP_PD_HEADER_SIZE			sizeof(PD_HEADER_T)
#define TRDP_PKT_SIZE_ATC_PD_SDR	sizeof(ATC_PD_SDR_T)

/* ATC_UDP PORT DEFINITION */
#define ATC1_U13_UDP_PORT	17224u
#define ATC1_U14_UDP_PORT	17225u
#define ATC1_U15_UDP_PORT	40001u
#define ATC2_U13_UDP_PORT	17227u
#define ATC2_U14_UDP_PORT	17228u
#define ATC2_U15_UDP_PORT	40002u

/* Ethernet_TX Destination Header Code */
#define TCMS_DET_HEADER		(0x80)
/* Ethernet_TX DATA SIZE */
#define TCMS_SD_DATA_SIZE	6
#define TCMS_SD_DATA 8
//__packed
typedef struct /* TRDP_Header Create */
{
    uint32_t  sequenceCounter;		/* (0~3)	: *< Unique counter (autom incremented)                     */
    uint16_t  protocolVersion;		/* (4~5)	: *< fix value for compatibility (set by the API)           */
    uint16_t  msgType;				/* (6~7)	: *< of datagram: PD Request (0x5072) or PD_MSG (0x5064)    */
    uint32_t  comId;				/* (8~11)	: *< set by user: unique id                                 */
    uint32_t  etbTopoCnt;			/* (12~15)	: *< set by user: ETB to use, '0' for consist local traffic */
    uint32_t  opTrnTopoCnt;			/* (16~19)	: *< set by user: direction/side critical, '0' if ignored   */
    uint32_t  datasetLength;		/* (20~23)	: *< length of the data to transmit 0...1432                */
    uint32_t  reserved;				/* (24~27)	: *< reserved for ServiceID/InstanceID support              */
    uint32_t  replyComId;			/* (28~31)	: *< used in PD request                                     */
    uint32_t  replyIpAddress;		/* (32~35)	: *< used for PD request                                    */
    uint32_t  frameCheckSum;		/* (36~39)	: *< CRC32 of header                                        */
} PD_HEADER_T;
//__packed 
typedef struct	/* TRDP_SD DATA Create..  Total Data */
{
	uint8_t  tcms_sd_data[256];
} ATC_SD_T;

//__packed
typedef struct	/* TRDP_SDR DATA Create.. Total Data 32 */
{
	uint8_t  tcms_sd_data[60];
	uint32_t crc32_val;
} ATC_SDR_T;

//__packed
typedef struct
{
    PD_HEADER_T		frameHead;
    ATC_SD_T		Data;
} ATC_PD_SD_T;

//__packed 
typedef struct
{
    PD_HEADER_T		frameHead;
    ATC_SDR_T		Data;
} ATC_PD_SDR_T;

typedef enum {
	TCMS_NO_ERR					=  0,
	TCMS_ERR					= (TCMS_NO_ERR-1),
	TCMS_ERR_BUFFER_EMPTY		= (TCMS_ERR-1),
	TCMS_ERR_BUFFER_FULL		= (TCMS_ERR_BUFFER_EMPTY-1),
	TCMS_ERR_PARAM				= (TCMS_ERR_BUFFER_FULL-1),
	TCMS_ERR_PKT_COMID			= (TCMS_ERR_PARAM-1),
	TCMS_ERR_PKT_CRC			= (TCMS_ERR_PKT_COMID-1),
	TCMS_ERR_PKT_MSG_TYPE		= (TCMS_ERR_PKT_CRC-1),
	TCMS_ERR_PKT_SEQ_CNT		= (TCMS_ERR_PKT_MSG_TYPE-1),
	TCMS_ERR_PKT_SEQ_CNT_SAME	= (TCMS_ERR_PKT_SEQ_CNT-1),
	TCMS_ERR_PKT_SIZE			= (TCMS_ERR_PKT_SEQ_CNT_SAME-1),
	TCMS_ERR_QUEUE_POP			= (TCMS_ERR_PKT_SIZE-1),
	TCMS_ERR_QUEUE_PUSH			= (TCMS_ERR_QUEUE_POP-1),
	TCMS_ERR_SOCKET_BUSY		= (TCMS_ERR_QUEUE_PUSH-1),
	TCMS_ERR_SOCKET_CONNECT		= (TCMS_ERR_SOCKET_BUSY-1),
	TCMS_ERR_SOCKET_CREATE		= (TCMS_ERR_SOCKET_CONNECT-1),
	TCMS_ERR_SOCKET_DISCONNECT	= (TCMS_ERR_SOCKET_CREATE-1),
	TCMS_ERR_SOCKET_RECEIVE		= (TCMS_ERR_SOCKET_DISCONNECT-1),
} TCMS_ERR_E;
typedef int8_t	TCMS_ERR_T;

//__packed
typedef struct
{
    uint8_t		destination_ip_address[4];
    uint16_t	destination_port_number;
    uint16_t	byte_size_of_data_packet;
} W5300_UDP_HEADER_T; // UDP header added by W5300

extern wiz_NetInfo	gWIZNETINFO_U13;
extern wiz_NetInfo	gWIZNETINFO_U14;
extern wiz_NetInfo	gWIZNETINFO_U15;
extern wiz_NetInfo*	pWIZNETINFO_1_TCMS;
extern wiz_NetInfo*	pWIZNETINFO_2_TCMS;
extern wiz_NetInfo*	pWIZNETINFO_3_DGNS;
extern NET_INFO_T	gNETINFO[NET_INFO_IDX_W5300_CNT];
extern NET_INFO_T*	pNETINFO_1_TCMS;
extern NET_INFO_T*	pNETINFO_2_TCMS;
extern NET_INFO_T*	pNETINFO_3_DGNS;
extern osMutexId_t Eth_MutexHandle;
extern osThreadId_t ethernet_rxHandle;
extern osThreadId_t dgns_txHandle;
extern osThreadId_t tcms_txHandle;
extern uint8_t eth_init_complete_flag;

extern void ethernet_rx_proc(void);
extern  uint16_t Ethernet_Udp_Port_Get_Proc(NET_INFO_T *p_net_h);
int8_t ethernet_init();
void wizchip_init(void *p_bsp_net_h_param);
void UsrCmd_Eth_IP(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);

#endif /* APPLICATION_USER_MLIB_ETHERNET_H_ */
