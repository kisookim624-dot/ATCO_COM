/*
 * tcms.c
 *
 *  Created on: 2023. 06. 24.
 *      Author: user
 */
/* Includes ------------------------------------------------------------------*/
#include "project_def.h"
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "CSIN_TYPE.h"
#include "cmsis_os.h"
#include "gpio.h"
#include "MW_w5300.h"
#include "MW_socket.h"
#include "ethernet.h"
#include "tcms.h"
#include "UsrCmdlnp.h"
#include "crc.h"
#include "MemLib.h"
#include "msg.h"
#include "board.h"
/* Includes End ------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
#if 0 //(_USE_EXTSRAM_FOR_TCMS_ETH)
uint8_t trdp_eth_rx_buffer[2][TRDP_SOC_NUM_CNT][TRDP_ETH_DATA_BUF_SIZE]	__attribute__ ((section(".EXTSRAM"))); // 8 * 2KB = 16KB
uint8_t trdp_eth_tx_buffer[2][TRDP_SOC_NUM_CNT][TRDP_ETH_DATA_BUF_SIZE]	__attribute__ ((section(".EXTSRAM"))); // 8 * 2KB = 16KB
#else
uint8_t trdp_eth_rx_buffer[2][TRDP_SOC_NUM_CNT][TRDP_ETH_DATA_BUF_SIZE]; // 8 * 2KB = 16KB
uint8_t trdp_eth_tx_buffer[2][TRDP_SOC_NUM_CNT][TRDP_ETH_DATA_BUF_SIZE]; // 8 * 2KB = 16KB
#endif

uint8_t tcms_rx_buf[128] = {0,};	/* Ethernet Rx Buffer -> Msgput SPI */
uint16_t tcms_sd_data_size = 0U;
/* Private variables end ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/
static TCMS_ERR_T   Tcms_Sdr_Recv_Proc(NET_INFO_T *p_net_h, uint8_t* buf);
static void Tcms_Rx_Buf_Proc(ATC_SDR_T *data);
static TCMS_ERR_T	Tcms_Sdr_Pkt_Check(NET_INFO_T	*p_net_h, ATC_SDR_T *p_sdr, uint16_t standard_size);
static  uint8_t Tcms_To_Cpu_Sdr_Proc(NET_INFO_T *p_net_h);
int8_t Cpu_To_Tcms_Sd_Proc(NET_INFO_T *p_net_h, uint8_t *data);
static void Cpu_Sd_Data_Make(NET_INFO_T *p_net_h, ATC_SD_T *d, uint8_t *data);
static void trdp_sdp_send(NET_INFO_T *p_net_h);
/* Private function prototypes end -----------------------------------------------*/

void trdp_net_info_init(NET_INFO_T* pNET, wiz_NetInfo* pWIZNET, uint8_t WizchipID,
		uint32_t FmcAddr, const CHAR08* pHostName)
{
	uint8_t i;
#if (_USE_DHCP)
	DHCP_INFO_T*	pDHCP;
#endif

	memset(pNET, 0, sizeof(NET_INFO_T));
	pNET->w5300_id = WizchipID;
	pNET->io_base_addr = FmcAddr;
	pNET->run_user_applications = __FALSE;
	pNET->p_wiznet = pWIZNET;
	for(i = 0u; i < TRDP_SOC_NUM_CNT; i ++)
	{
		pNET->p_rx_buffer[i] = trdp_eth_rx_buffer[0][i];
		pNET->p_tx_buffer[i] = trdp_eth_tx_buffer[0][i];
	}

	pNET->socket.w5300_id = pNET->w5300_id;
	pNET->socket.io_base_addr = pNET->io_base_addr;
	pNET->socket.sock_any_port = SOCK_ANY_PORT_NUM;

//	pNET->w5300.mr_reg = MR_RDH;	// Read Data Hold Time	
	pNET->w5300.socket[TRDP_SOC_NUM_DHCP  ].mr_reg = Sn_MR_UDP;	
#if (UDP_MULTICAST)
	pNET->w5300.socket[TRDP_SOC_NUM_PD_OD ].mr_reg = Sn_MR_MULTI | Sn_MR_MC;
	pNET->w5300.socket[TRDP_SOC_NUM_PD_SD ].mr_reg = Sn_MR_MULTI | Sn_MR_MC;
	pNET->w5300.socket[TRDP_SOC_NUM_VDU_SD].mr_reg = Sn_MR_MULTI | Sn_MR_MC;
#else	/* UDP - Singlecast */
	pNET->w5300.socket[TRDP_SOC_NUM_PD_OD ].mr_reg =  Sn_MR_MC;
	pNET->w5300.socket[TRDP_SOC_NUM_PD_SD ].mr_reg =  Sn_MR_MC;
	pNET->w5300.socket[TRDP_SOC_NUM_VDU_SD].mr_reg =  Sn_MR_MC;
#endif
	pNET->w5300.socket[TRDP_SOC_NUM_MD    ].mr_reg = Sn_MR_ND;
#if (_USE_TCP_LOOPBACK)
	pNET->w5300.socket[TCMS_SOC_NUM_TCP_TEST].mr_reg = Sn_MR_ND;
#endif
#if (_USE_UDP_LOOPBACK)

#if (UDP_MULTICAST)
	//pNET->w5300.socket[TCMS_SOC_NUM_UDP_TEST].mr_reg = Sn_MR_MULTI | Sn_MR_MC;
#else	/* UDP - Singlecast */
	pNET->w5300.socket[TCMS_SOC_NUM_UDP_TEST].mr_reg =   Sn_MR_MC;
#endif
#endif
#if	(_W5300_NEW_RX_TX_MEM_SIZE_SETTING)
	pNET->w5300.rx_mem_size[TRDP_SOC_NUM_DHCP  ] =  8U;
	pNET->w5300.rx_mem_size[TRDP_SOC_NUM_PD_OD ] =  8U;
	pNET->w5300.rx_mem_size[TRDP_SOC_NUM_PD_SD ] = 56U;
	pNET->w5300.rx_mem_size[TRDP_SOC_NUM_VDU_SD] =  8U;
	pNET->w5300.rx_mem_size[TRDP_SOC_NUM_MD    ] =  8U; // Rx = 88KB

	pNET->w5300.tx_mem_size[TRDP_SOC_NUM_DHCP  ] = 8U;
	pNET->w5300.tx_mem_size[TRDP_SOC_NUM_PD_OD ] = 8U;
	pNET->w5300.tx_mem_size[TRDP_SOC_NUM_PD_SD ] = 8U;
	pNET->w5300.tx_mem_size[TRDP_SOC_NUM_VDU_SD] = 8U;
	pNET->w5300.tx_mem_size[TRDP_SOC_NUM_MD    ] = 8U; // Tx = 40KB // Rx + Tx = 128KB

	for (i = 5u; i < MAX_SOCK_NUM; i++)
	{
		pNET->w5300.rx_mem_size[i] = 0U;
		pNET->w5300.tx_mem_size[i] = 0U;
	}
#endif

#if (_USE_DHCP)
	pDHCP = &pNET->dhcp;
	String_Copy(pDHCP->HOST_NAME, pHostName);
	memcpy(pDHCP->DHCP_CHADDR, pNET->p_wiznet->mac, 6);
	pDHCP->w5300_id     = pNET->w5300_id;
	pDHCP->io_base_addr = pNET->io_base_addr;
	pDHCP->p_socket_h   = &(pNET->socket);
	pDHCP->p_wiznet     = pNET->p_wiznet;
	pDHCP->dhcp_state   = STATE_DHCP_INIT;
	pDHCP->dhcp_lease_time  = INFINITE_LEASETIME;
	pDHCP->dhcp_tick_next   = DHCP_WAIT_TIME;
	pDHCP->dhcp_ip_assign   = wizchip_dhcp_ip_assign;   /* handler to be called when the IP address from DHCP server is first assigned */
	pDHCP->dhcp_ip_update   = wizchip_dhcp_ip_update;   /* handler to be called when the IP address from DHCP server is updated */
	pDHCP->dhcp_ip_conflict = MW_default_ip_conflict; /* handler to be called when the IP address from DHCP server is conflict */
#else

#if (_TRDP_ETH_ACTIVE_STANDBY)
	if (g_trdp_active_w5300_id == 0U)
	{
		g_trdp_active_w5300_id	= pNET->w5300_id;
	}
#endif

#endif
}

static void trdp_w5300_reset(void)
{
	MW_Set_MR(pNETINFO_1_TCMS->io_base_addr, MR_RST);
	MW_Set_MR(pNETINFO_2_TCMS->io_base_addr, MR_RST);
}

static void trdp_w5300_init(void)
{
	wizchip_init((void *) pNETINFO_1_TCMS);
	wizchip_init((void *) pNETINFO_2_TCMS);
}

void trdp_ethernet_init(void)
{

#if (_USE_DHCP)
	DHCP_INFO_T*	p_dhcp_h;
#endif
	trdp_net_info_init(pNETINFO_1_TCMS, pWIZNETINFO_1_TCMS, W5300_ID_1_TCMS, FMC_ADDRESS_W5300_1_TCMS, HOST_NAME_1_TCMS);
	trdp_net_info_init(pNETINFO_2_TCMS, pWIZNETINFO_2_TCMS, W5300_ID_2_TCMS, FMC_ADDRESS_W5300_2_TCMS, HOST_NAME_2_TCMS);

	trdp_w5300_reset();
	osDelay(500);
	trdp_w5300_init();
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Tcms_Process
|  BRIEF      : TCMS_to_CPU Ethernet Data Send Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Tcms_Process(void)
{
	if(Com_Id_Setting_Flag == ATC1_COM_ID)
	{
		Tcms_To_Cpu_Sdr_Proc(pNETINFO_1_TCMS);		/* Ethernet#2_RX Logic(U13) */
	}
	else if(Com_Id_Setting_Flag == ATC2_COM_ID)
	{
		Tcms_To_Cpu_Sdr_Proc(pNETINFO_2_TCMS);		/* Ethernet#2_RX Logic(U14) */
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Tcms_To_Cpu_Sdr_Proc
|  BRIEF      : TCMS -> CPU Ethernet Send SDR Data
|  PARAMETERS : p_net_h
|  RETURNS    : fn_r
+----------------------------------------------------------------------------*/
uint8_t Tcms_To_Cpu_Sdr_Proc(NET_INFO_T *p_net_h)
{
	int				fn_r = 1;
	TCMS_ERR_T		tcms_err;
	void*			pv = (void*) p_net_h->p_rx_buffer[TRDP_SOC_NUM_PD_SD];
#if 0	/* TRDP Variable Declaration */
    PD_HEADER_T*	p_pd_header = (PD_HEADER_T*) pv;
    ATC_PD_SDR_T*	p_pd_sdr = (ATC_PD_SDR_T*) pv;
    ATC_SDR_T*	p_sdr = &p_pd_sdr->Data;
#endif

	ATC_SDR_T*		p_sdr = (ATC_SDR_T*) pv;
	
	if (NULL == p_net_h)
	{
		PRINTF_ERROR("[TCMS_RX] TRDP_SDR PARAM ERROR\r\n");
		fn_r = 0;
	}
	else
	{
		/* READ DATA FROM W5300 */
		if (Tcms_Sdr_Recv_Proc(p_net_h, (uint8_t *) p_net_h->p_rx_buffer[TRDP_SOC_NUM_PD_SD]) != TCMS_NO_ERR)
		{
			fn_r = 0;
			PRINTF_ERROR("[TCMS_RX] recv error ...\r\n");
		}
		else if (0u == p_net_h->w5300.socket[TRDP_SOC_NUM_PD_SD].recv_size)	/* Receive -> 0... */
		{
			//mprintf("[ETH_RX] recv_size 0... \r\n");
			fn_r = 0;
		}
		else if (p_net_h->w5300.socket[TRDP_SOC_NUM_PD_SD].recv_size < sizeof(ATC_SDR_T))	/* Receive < Packet Size */
		{
			PRINTF_ERROR("[TCMS_RX] PKT Size Error\r\n");
			fn_r = 1;
		}
		else
		{
			tcms_err = Tcms_Sdr_Pkt_Check(p_net_h, p_sdr, (uint16_t)sizeof(ATC_SDR_T)); /* RX_Data Packet Check */
			
			if(tcms_err != TCMS_NO_ERR)
			{
				fn_r = 1;
				PRINTF_ERROR("[TCMS_RX] PKT Check fail\r\n");
			}
			else
			{
				/* Ethrnet_Receive Logic */
				Tcms_Rx_Buf_Proc(p_sdr);
				if ((com_flag & COM_FLAG_TCMS_RX) == COM_FLAG_TCMS_RX)
				{
					mprintf("U%d -> \r\r", p_net_h->w5300_id == 13 ? 13 : 14);
					HEXA_View_new((uint8_t *)"[TCMS_RX] Data Packet", (uint8_t *)p_sdr, 64, 8);
				}
			}
		}
	}	
    return fn_r;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Tcms_Sdr_Recv_Proc
|  BRIEF      : TCMS_SDR Data Receive Function
|  PARAMETERS : p_net_h, buf
|  RETURNS    : fn_r
+----------------------------------------------------------------------------*/
TCMS_ERR_T Tcms_Sdr_Recv_Proc(NET_INFO_T *p_net_h, uint8_t* buf)
{
	TCMS_ERR_T		fn_r = TCMS_NO_ERR;
	SOCKET_INFO_T*	p_socket_h;
	int32_t 		ret = 0;
	uint16_t		w5300_rx_data_size = 0;
	uint16_t		recv_size;
	uint8_t			s_status;
	uint8_t			mc_group_mac[6];	// Multicast-Group H/W address (01:00:5e:00:00:00 ~ 01:00:5e:7f:ff:ff)
	uint8_t			mc_group_ip[4] = {192,168,0,10};		// Multicast-Group IP address
	uint16_t		udp_port = 0U;

	udp_port = Ethernet_Udp_Port_Get_Proc(p_net_h);

#if (UDP_MULTICAST)
	if(p_net_h->w5300_id == W5300_ID_1_TCMS)
	{		
		SET_MULTICAST1_IP_ATC_SD(mc_group_ip);
	}
	else if(p_net_h->w5300_id == W5300_ID_2_TCMS)
	{
		SET_MULTICAST2_IP_ATC_SD(mc_group_ip);
	}
#endif
	if ((p_net_h == NULL) || (buf == NULL))
	{
		PRINTF_ERROR("[TCMS_RX] TCMS_SDR PARAM ERROR\r\n");
		fn_r = TCMS_ERR_PARAM;
	}
	else
	{
		p_socket_h = &(p_net_h->socket);
		p_net_h->w5300.socket[TRDP_SOC_NUM_PD_SD].recv_size = 0u;
		
		s_status = MW_Get_Sn_SR(p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD);
		switch(s_status) {
			case SOCK_UDP:
					/* GET RX DATA LENGTH */
					w5300_rx_data_size = (uint16_t) MW_Get_Sn_RX_RSR(p_socket_h, TRDP_SOC_NUM_PD_SD);
					recv_size = w5300_rx_data_size;
		
					/* If the received data is smaller than the data that should be received normally... */
					if (w5300_rx_data_size < sizeof(ATC_SDR_T))
					{
						fn_r = TCMS_NO_ERR;
						/* What if the size is a few bytes less than zero? */
						if(w5300_rx_data_size != 0U)
						{
							PRINTF_ERROR("[TCMS_RX] What is This Case??? What should i do??? Nothing??? : SDR Rcv Size is %d\n", w5300_rx_data_size);
						}
					}
					/* If the received data is larger than or equal to the data that should be received normally.. */
					else
					{
						if (TRDP_ETH_DATA_BUF_SIZE < recv_size)
						{
							recv_size = TRDP_ETH_DATA_BUF_SIZE;
						}		
						/* READ RX DATA */
						ret = MW_recvfrom(p_socket_h, TRDP_SOC_NUM_PD_SD, buf, recv_size, mc_group_ip, (uint16_t *)&udp_port);						
						if (SOCK_BUSY == ret)
						{						
							MW_close(p_socket_h, TRDP_SOC_NUM_PD_SD);
							p_net_h->w5300.socket[TRDP_SOC_NUM_PD_SD].rx_busy_cnt ++;
							fn_r = TCMS_ERR_SOCKET_BUSY;
							PRINTF_ERROR("[TCMS_RX] Rcv SOCK_BUSY\r\n");
						}
						else if (ret < 0)
						{
							MW_close(p_socket_h, TRDP_SOC_NUM_PD_SD);
							fn_r = TCMS_ERR_SOCKET_RECEIVE;
							PRINTF_ERROR("[TCMS_RX] RCV ret < 0 \r\n");
						}
						else if (ret == ((int32_t) w5300_rx_data_size))
						{						
							MW_close(p_socket_h, TRDP_SOC_NUM_PD_SD);
							fn_r = TCMS_ERR_SOCKET_RECEIVE;
							PRINTF_ERROR("[TCMS_RX] Rcv ret == rx_data_size %02x\r\n", ret);
						}
						/* CHECK PACKET SIZE */
						else if (ret < ((int32_t) sizeof(ATC_SDR_T)))
						{
							fn_r = TCMS_ERR_SOCKET_RECEIVE;
							PRINTF_ERROR("[TCMS_RX] ret < ATC_SDR Size -> %02x\r\n", ret);
						}
						else
						{
							p_net_h->w5300.socket[TRDP_SOC_NUM_PD_SD].recv_size = (uint16_t) ret;
							PRINTF_TCMS_DBG("[TCMS_RX] Rcv Ok ret -> %d\r\n",ret);
						}
					}
					break;
				case SOCK_CLOSED:
					mc_group_mac[0] = 0x01U;
					mc_group_mac[1] = 0x00U;
					mc_group_mac[2] = 0x5EU;
					mc_group_mac[3] = mc_group_ip[1] & 0x7FU;
					mc_group_mac[4] = mc_group_ip[2];
					mc_group_mac[5] = mc_group_ip[3];
#if (UDP_MULTICAST)				
					MW_Set_Sn_DHAR( p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD, mc_group_mac);
					MW_Set_Sn_DIPR( p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD, mc_group_ip);
					MW_Set_Sn_DPORT(p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD, udp_port);
#endif		
#ifdef _TRDP_IP_HEADER_TOS
					MW_Set_Sn_TOSR(p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD, (_TRDP_IP_HEADER_TOS));
#endif
#if (UDP_MULTICAST)	/* UDP-Multicast */
					ret = MW_socket(p_socket_h, TRDP_SOC_NUM_PD_SD, Sn_MR_UDP, udp_port, Sn_MR_MULTI);
#else					
					ret = MW_socket(p_socket_h, TRDP_SOC_NUM_PD_SD, Sn_MR_UDP, udp_port, 0x00);
#endif
					if (ret != (int32_t) TRDP_SOC_NUM_PD_SD)
					{
						//mprintf("U%d:"TRDP_LOG_TAG_ATC_SDR":SOCKET CREATE ERROR: error=%d,sn=%d\n",p_net_h->w5300_id, ret, TRDP_SOC_NUM_PD_SD);
							
						fn_r = TCMS_ERR_SOCKET_CREATE;
					}
					else
					{
						uint8_t dhar[6];
						MW_Get_Sn_DHAR(p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD, dhar);				
					}
					break;

				default :
					break;
				}
	}
	return fn_r;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Tcms_Sdr_Pkt_Check
|  BRIEF      : TCMS_SDR Data Packet Check(Size, Crc)
|  PARAMETERS : p_net_h, p_sdr, standard_size
|  RETURNS    : fn_r
+----------------------------------------------------------------------------*/
TCMS_ERR_T Tcms_Sdr_Pkt_Check(NET_INFO_T *p_net_h, ATC_SDR_T *p_sdr, uint16_t standard_size)
{
	
	TCMS_ERR_T		fn_r = TCMS_NO_ERR;
	uint32_t	 	check_crc32, recv_crc32 = 0;
	
	/* Check Packet Size */
	if(p_net_h->w5300.socket[TRDP_SOC_NUM_PD_SD].recv_size != standard_size)
	{
		PRINTF_ERROR("[TCMS_RX] recv size pkt Error\r\n");
		fn_r = TCMS_ERR_PKT_SIZE;
	}
	/* test Ethernet TCMS Packet Check */
	else
	{
		/* Check Crc32 */
		memcpy(&recv_crc32, &p_sdr->crc32_val, 4U);
		check_crc32 = Csin_update_crc(crc32_init_val_csin, (uint8_t *)p_sdr, sizeof(ATC_SDR_T) - (uint32_t)4U);

		if(check_crc32 != recv_crc32)	/* Receive CRC32 CALC CRC32 Compare!!! */
		{		
			PRINTF_ERROR("[TCMS_RX] CRC Error Rcv -> %08x,  calc -> %08x\r\n",recv_crc32, check_crc32);
			fn_r = TCMS_ERR_PKT_CRC;
		}
	}
	return fn_r;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Tcms_Rx_Buf_Proc
|  BRIEF      : Ethernet Rx Buffer Save Function
|  PARAMETERS : data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Tcms_Rx_Buf_Proc(ATC_SDR_T *data)
{
	memset(&tcms_rx_buf, 0, 128);	
	memcpy(tcms_rx_buf, data, sizeof(ATC_SDR_T));
	Tcms_To_Spi_Msg_Put(tcms_rx_buf);	/* Eth_rx Buffer -> SPI TX Buffer Msg Put!!! */
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : ethernet_tx_proc
|  BRIEF      : CPU SD Data -> ATC_COM(Response) Ethernet Tx Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void tcms_tx_proc(void)
{

 osStatus_t status;
 DATA08 msg[256] = {0, };

 for(;;)
 {
  	/* CPU_SD Data Ethernet Send */
	status = osMessageQueueGet(tcms_MsgQueueHandle, &msg, NULL, osWaitForever);

	if(status == osOK)
	{
		if(Com_Id_Setting_Flag == ATC1_COM_ID)
		{
			Cpu_To_Tcms_Sd_Proc(pNETINFO_1_TCMS, msg);	 /* Ethernet#1_TX Logic(U13) */
		}
		else if(Com_Id_Setting_Flag == ATC2_COM_ID)
		{
			Cpu_To_Tcms_Sd_Proc(pNETINFO_2_TCMS, msg);   /* Ethernet#2_TX Logic(U14) */
		}
	}
	else
	{
		osDelay(1);
	}
 }
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Cpu_To_Tcms_Sd_Proc
|  BRIEF      : CPU -> TCMS Ethernet Send SD Data
|  PARAMETERS : p_net_h, data
|  RETURNS    : fn_r
+----------------------------------------------------------------------------*/
int8_t Cpu_To_Tcms_Sd_Proc(NET_INFO_T *p_net_h, uint8_t *data)
{

	int8_t	fn_r  = 0;

	if(p_net_h == NULL)
	{
		PRINTF_ERROR("[TCMS_TX]CPU_SD_DATA : PARAM ERROR\r\n");
	}
	else
	{
		ATC_PD_SD_T*	p_pd_sdp	= NULL; /* TRDP_Header + TRDP_Data */
		PD_HEADER_T*	p_pd_header = NULL; /* TRDP_Header */
		ATC_SD_T*		p_sdp		= NULL; /* TRDP_Data */	
		void*			trdp_data = (void *) p_net_h->p_tx_buffer[TRDP_SOC_NUM_PD_SD];
		
		p_pd_sdp	= (ATC_PD_SD_T*) trdp_data;
		p_pd_header = &p_pd_sdp->frameHead;	/* TRDP_HEADER */
		p_sdp       = &p_pd_sdp->Data;		/* TRDP DATA */

		/* CPU_SD_DATA  Value Initialization */
		memset(p_net_h->p_tx_buffer[TRDP_SOC_NUM_PD_SD], 0, sizeof(ATC_PD_SD_T));

		/* CPU_SD_DATA Create */
		Cpu_Sd_Data_Make(p_net_h, p_sdp, data);

		/* CPU_SD_DATA Send Function */
		trdp_sdp_send(p_net_h);
	}
	
	return fn_r;
}

void Cpu_Sd_Data_Make(NET_INFO_T *p_net_h, ATC_SD_T *d, uint8_t *data)
{
#if 1	/* Receive Size Setting */
	tcms_sd_data_size = *(uint16_t*)&data[TCMS_SD_DATA_SIZE];
	memcpy(&d->tcms_sd_data, &data[TCMS_SD_DATA], tcms_sd_data_size);

#else	/* Static Size Setting */
	//memcpy(&d->tcms_sd_data, &data[8], 44U);
	tcms_sd_data_size = 44U;
	memcpy(&d->tcms_sd_data, &test_idx, tcms_sd_data_size);
#endif
}

void trdp_sdp_send(NET_INFO_T *p_net_h)
{
		int32_t 		ret;
		SOCKET_INFO_T*	p_socket_h;
		DATA08 		mc_group_mac[6];	// Multicast-Group H/W address (01:00:5e:00:00:00 ~ 01:00:5e:7f:ff:ff)
		DATA08 		mc_group_ip[4] = {192,168,0,10};	// Multicast-Group IP Address
		DATA16		size, sentsize;
		DATA16		udp_port = 0U;
		p_socket_h = &(p_net_h->socket);

		udp_port = Ethernet_Udp_Port_Get_Proc(p_net_h);

#if (ETH_COM_TYPE)  /* UDP Logic */
					switch(MW_Get_Sn_SR(p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD))
					{
						case SOCK_UDP :
#if 1
							size = tcms_sd_data_size;
#else	
							size = (uint16_t) 44U;	/* Ethernet Send Size Setting */
#endif	
							if ((size % 4U) != 0U)
							{
								size += (4U - (size % 4U));
							}
							sentsize = 0U;
				
							while(sentsize != size)
							{
								/* Ethernet Send */					
								ret = MW_sendto(p_socket_h, TRDP_SOC_NUM_PD_SD, (uint8_t *) 
								&p_net_h->p_tx_buffer[TRDP_SOC_NUM_PD_SD][sizeof(PD_HEADER_T)], (size - sentsize), mc_group_ip, udp_port);
								if(ret < 0)
								{
									PRINTF_ERROR("[TCMS_TX] TRDP_SEND ERROR\r\n");
									break;
								}
								else
								{
									if ((com_flag & COM_FLAG_TCMS_TX) == COM_FLAG_TCMS_TX)
									{
										if(p_net_h->w5300_id == W5300_ID_1_TCMS)
										{		
											HEXA_View_new((uint8_t *)"[TCMS_TX] CPU_SD_U13_SEND", &p_net_h->p_tx_buffer[TRDP_SOC_NUM_PD_SD][sizeof(PD_HEADER_T)], tcms_sd_data_size,8); 						
										}
										else if(p_net_h->w5300_id == W5300_ID_2_TCMS)
										{
											HEXA_View_new((uint8_t *)"[TCMS_TX] CPU_SD_U14_SEND", &p_net_h->p_tx_buffer[TRDP_SOC_NUM_PD_SD][sizeof(PD_HEADER_T)], tcms_sd_data_size,8); 						
										}
									}
									PRINTF_TCMS_DBG("[TCMS_TX] CPU_SDR Data TCMS TX OK\r\n");
								}
								sentsize += (uint16_t) ret; // Don't care SOCKERR_BUSY, because it is zero.
							}
							if (ret >= 0)
							{
							
							}
							break;
				
						case SOCK_CLOSED:
							//SET_MULTICAST_IP_ATC_SD(mc_group_ip);
							mc_group_mac[0] = 0x01U;
							mc_group_mac[1] = 0x00U;
							mc_group_mac[2] = 0x5EU;
							mc_group_mac[3] = mc_group_ip[1] & 0x7FU;
							mc_group_mac[4] = mc_group_ip[2];
							mc_group_mac[5] = mc_group_ip[3];

							/* We send UDP packets to the address */
#if (UDP_MULTICAST)
							MW_Set_Sn_DHAR (p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD, mc_group_mac);
							MW_Set_Sn_DIPR (p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD, mc_group_ip);
							MW_Set_Sn_DPORT(p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD, udp_port);
#endif			
							ret = MW_socket(p_socket_h, TRDP_SOC_NUM_PD_SD, Sn_MR_UDP, udp_port, 0x00U);
#if (UDP_MULTICAST)						
							ret = MW_socket(p_socket_h, TRDP_SOC_NUM_PD_SD, Sn_MR_UDP, udp_port, Sn_MR_MULTI);
#endif			
							if (ret != (int32_t) TRDP_SOC_NUM_PD_SD)
							{
								PRINTF_ERROR("[TCMS_TX] TRDP_SOCKET CREATE ERROR\r\n");
							}
							else
							{
								uint8_t dhar[6];
								MW_Get_Sn_DHAR(p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD, dhar);
								PRINTF_TCMS_DBG("[TCMS_TX] TRDP_SOCKET OPEND\r\n");
							}
							break;	
						default :
							break;
					}						
#else	/* TCP Logic */
			switch(MW_Get_Sn_SR(p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD))
			{
				case SOCK_ESTABLISHED:
					if(MW_Get_Sn_IR(p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD) & Sn_IR_CON) // Socket n interrupt register mask; TCP CON interrupt = connection with peer is successful
					{
						MW_Set_Sn_IR(p_net_h->io_base_addr, TRDP_SOC_NUM_PD_SD, Sn_IR_CON);  // this interrupt should be write the bit cleared to '1'
					}
					//////////////////////////////////////////////////////////////////////////////////////////////
					// Data Transaction Parts; Handle the [data receive and send] process
					//////////////////////////////////////////////////////////////////////////////////////////////
					size = (uint16_t) 44U;
					
					if ((size % 4U) != 0U)
					{
						size += (4U - (size % 4U));
					}
					sentsize = 0U;
					while(sentsize != size)
					{
						ret = MW_send(p_socket_h, TRDP_SOC_NUM_PD_SD, (uint8_t *) 
						&p_net_h->p_tx_buffer[TRDP_SOC_NUM_PD_SD][sizeof(PD_HEADER_T) + 8U], (size - sentsize));
						if(ret < 0)
						{
							MW_close(p_socket_h, TRDP_SOC_NUM_PD_SD);
							PRINTF_ERROR("[TCMS_TX] TRDP_SEND ERROR\r\n");
							break;
						}
						else
						{

						}
						sentsize += (uint16_t) ret; // Don't care SOCKERR_BUSY, because it is zero.
					}
					if (ret >= 0)
					{
				
					}
#if 0	/* RCV*/
					size = MW_Get_Sn_RX_RSR(p_socket_h, TRDP_SOC_NUM_PD_SD); // Sn_RX_RSR: Socket n Received Size Register, Receiving data length
					if (size > 0u)
					{
						if(size > TRDP_ETH_DATA_BUF_SIZE) { size = TRDP_ETH_DATA_BUF_SIZE; } // TRDP_ETH_DATA_BUF_SIZE means user defined buffer size (array)
						ret = MW_recv(p_socket_h, TRDP_SOC_NUM_PD_SD, &p_net_h->p_rx_buffer[TRDP_SOC_NUM_PD_SD], size); // Data Receive process (H/W Rx socket buffer -> User's buffer)
		
						if(ret <= 0) { return ret; } // If the received data length <= 0, receive failed and process end
						size = (uint16_t)ret;
						sentsize = 0;
		
						// Data sentsize control
						while(size != sentsize)
						{
							ret = MW_send(p_socket_h, TRDP_SOC_NUM_PD_SD,(uint8_t *) &p_net_h->p_tx_buffer[TRDP_SOC_NUM_PD_SD][sizeof(PD_HEADER_T) + 8U], (size - sentsize)); // Data send process (User's buffer -> Destination through H/W Tx socket buffer)
							if(ret < 0) // Send Error occurred (sent data length < 0)
							{
								MW_close(p_socket_h, TRDP_SOC_NUM_PD_SD);
								return ret;
							}
							sentsize += ret; // Don't care SOCKERR_BUSY, because it is zero.
						}									
					}
#endif
					break;
				case SOCK_CLOSE_WAIT:
					ret = MW_disconnect(p_socket_h, TRDP_SOC_NUM_PD_SD); // 210429_1
					if (ret != SOCK_OK) { return ret; }
					break;
		
				case SOCK_INIT:
					ret = MW_listen(p_socket_h, TRDP_SOC_NUM_PD_SD); // 210429_1
					if (ret != SOCK_OK)
					{
						return ret;
					}
					else
					{
						
					}
					break;
				case SOCK_CLOSED:
					MW_close(p_socket_h, TRDP_SOC_NUM_PD_SD);
					ret = MW_socket(p_socket_h, TRDP_SOC_NUM_PD_SD, Sn_MR_TCP, udp_port, 0x00); // 210517_2, for test
					if (ret != (int32_t)TRDP_SOC_NUM_PD_SD)
					{
						return ret; // TCP socket open with 'any_port' port number
					}
					else
					{

					}
					break;
				default:
					break;
			}
#endif
}

