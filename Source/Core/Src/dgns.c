/*
 * dgns.c
 *
 *  Created on: 2023. 06. 24.
 *      Author: user
 */
 
/* Includes ------------------------------------------------------------------*/
#include "project_def.h"
#include <stdlib.h>
#include <stdint.h>
#include "CSIN_TYPE.h"
#include "cmsis_os.h"
#include "gpio.h"
#include "MW_w5300.h"
#include "MW_socket.h"
#include "ethernet.h"
#include "usart.h"
#include "UsrCmdlnp.h"
#include "MemLib.h"
#include "crc.h"
#include "tcms.h"
#include "msg.h"
#include "dgns.h"
/* Includes End ------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
#if (_USE_EXTSRAM_FOR_DGNS_ETH)
uint8_t 			ethTransBuffer[MAX_ETH_WRITE_SIZE]	__attribute__ ((section(".EXTSRAM")));
uint8_t				ethReadBuffer[MAX_ETH_READ_SIZE]    __attribute__ ((section(".EXTSRAM")));
#else
uint8_t 			ethTransBuffer[MAX_ETH_WRITE_SIZE];
uint8_t				ethReadBuffer[MAX_ETH_READ_SIZE];
#endif

uint16_t dgns_sd_data_size = 0U;
uint8_t dgns_rx_buf[120] = {0U,};
uint8_t eth_group_ip[4] = {0U,};

/* Private variables end ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/
static DGNS_ERR_T Dgns_Sdr_Recv_Proc(NET_INFO_T *p_net_h, uint8_t* buf);
DGNS_ERR_T Dgns_Sdr_Pkt_Check(NET_INFO_T *p_net_h, DGNS_SDR_T *d_sdr, uint16_t standard_size);
static void Dgns_Rx_Buf_Proc(DGNS_SDR_T *data);
static uint8_t Dgns_To_Cpu_Sdr_Proc(NET_INFO_T *p_net_h);
static int8_t Cpu_To_Dgns_Sd_Proc(NET_INFO_T *p_net_h, uint8_t *data);
static void Cpu_Dgns_Sd_Data_Make(DGNS_ATC_SD_T *d, uint8_t *data);
static void Dgns_Sdp_Send(NET_INFO_T *p_net_h, DGNS_ATC_SD_T *dgns_data);
/* Private function prototypes end -----------------------------------------------*/

/*---------------------------------------------------------------------------
|  FUNCTIONS	: dgns_ethernet_init
|  BRIEF		: 진단?�로그램/?�험기용 ?�더??처리 초기??
|  PARAMETERS	: none
|  RETURNS		: none
+----------------------------------------------------------------------------*/
static void dgns_net_init(void)
{
	int i;
	NET_INFO_T *p_eth_h;
#if (_W5300_NEW_RX_TX_MEM_SIZE_SETTING)
	uint16_t	mem_size_sum = 0u;
#endif

	p_eth_h = pNETINFO_3_DGNS;
	memset(p_eth_h, 0, sizeof(NET_INFO_T));
	p_eth_h->w5300_id = W5300_ID_3_DGNS;
	p_eth_h->io_base_addr = FMC_ADDRESS_W5300_3_DGNS;
	p_eth_h->run_user_applications = __FALSE;
	p_eth_h->p_wiznet = pWIZNETINFO_3_DGNS;
	p_eth_h->socket.w5300_id = p_eth_h->w5300_id;
	p_eth_h->socket.io_base_addr = p_eth_h->io_base_addr;
	p_eth_h->socket.sock_any_port = SOCK_ANY_PORT_NUM;

	for(i = 0; i < ((int) MAX_SOCK_NUM); i++)
	{
		p_eth_h->w5300.socket[i].mr_reg = Sn_MR_ND;
	}

#if	(_W5300_NEW_RX_TX_MEM_SIZE_SETTING)
	p_eth_h->w5300.rx_mem_size[DGNS_W5300_SOCKET_NUMBER] = 56u;
	p_eth_h->w5300.rx_mem_size[1] = 8u; // Rx = 64KB

	p_eth_h->w5300.tx_mem_size[DGNS_W5300_SOCKET_NUMBER] = 56u;
	p_eth_h->w5300.tx_mem_size[1] = 8u; // Tx = 64KB // Rx + Tx = 128KB

	for (i = 2; i < ((int) MAX_SOCK_NUM); i++)
	{
		p_eth_h->w5300.rx_mem_size[i] = 0u;
		p_eth_h->w5300.tx_mem_size[i] = 0u;
	}

	/* Dgns Memory Check */
	for (i = 0; i < ((int) MAX_SOCK_NUM); i++)
	{
		mem_size_sum += p_eth_h->w5300.rx_mem_size[i];
		mem_size_sum += p_eth_h->w5300.tx_mem_size[i];
	}
	if (mem_size_sum != 128u)
	{
		mprintf("DGNS:W5300 MEMORY SIZE SETTING ERROR: MemSizeSum=%d\r\n", mem_size_sum);
	}
#endif

	p_eth_h->p_rx_buffer[DGNS_W5300_SOCKET_NUMBER] = &ethReadBuffer[0];
	p_eth_h->p_tx_buffer[DGNS_W5300_SOCKET_NUMBER] = &ethTransBuffer[0];
}

static void dgns_w5300_reset(void)
{
#if (_W5300_NEW_SW_RESET)
	MW_Set_MR(pNETINFO_3_DGNS->io_base_addr, MR_RST);
	wait_time = 500/TASK_NET_PERIOD;
#endif
}

static void dgns_w5300_init(void)
{
	wizchip_init((void *) &gNETINFO[NET_INFO_IDX_3_DGNS]);
}

void dgns_ethernet_init(void)
{
	dgns_net_init();

	dgns_w5300_reset();
	osDelay(500);
	dgns_w5300_init();
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Dgns_Process
|  BRIEF      : Dgns_rx Function(PC -> COM W5300 Chip U15)
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Dgns_Process(void)
{
	Dgns_To_Cpu_Sdr_Proc(pNETINFO_3_DGNS);	/* DGNS_Receive Logic */
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Dgns_To_Cpu_Sdr_Proc
|  BRIEF      : DGNS(U15) -> CPU Ethernet Send SDR Data
|  PARAMETERS : p_net_h
|  RETURNS    : fn_r
+----------------------------------------------------------------------------*/
uint8_t Dgns_To_Cpu_Sdr_Proc(NET_INFO_T *p_net_h)
{
	int				fn_r = 1;
	DGNS_ERR_T		dgns_err;
	void*			pv = (void*) p_net_h->p_rx_buffer[DGNS_W5300_SOCKET_NUMBER];
	DGNS_SDR_T*		d_sdr = (DGNS_SDR_T*) pv;
	
	if (NULL == p_net_h)
	{
		PRINTF_ERROR("[DGNS_RX] TRDP_SDR PARAM ERROR\r\n");	/* Dgns Parameter Error.. */
		fn_r = 0;
	}
	else
	{
		/* READ DATA FROM W5300 */
		if (Dgns_Sdr_Recv_Proc(p_net_h, (uint8_t *) p_net_h->p_rx_buffer[DGNS_W5300_SOCKET_NUMBER]) != DGNS_NO_ERR)
		{
			fn_r = 0;
			PRINTF_ERROR("[DGNS_RX] recv error ...\r\n");
		}
		else if (p_net_h->w5300.socket[DGNS_W5300_SOCKET_NUMBER].recv_size == 0u)	/* Receive -> 0... */
		{
			fn_r = 0;
		}
		else if (p_net_h->w5300.socket[DGNS_W5300_SOCKET_NUMBER].recv_size < sizeof(DGNS_SDR_T))	/* Receive < Packet Size */
		{
			PRINTF_ERROR("[DGNS_RX] PKT Size Error\r\n");
			fn_r = 1;
		}
		else
		{			
			dgns_err = Dgns_Sdr_Pkt_Check(p_net_h, d_sdr, (uint16_t)sizeof(DGNS_SDR_T)); /* Dgns RX_Data Packet(Size, Crc) Check */
			
			if(dgns_err != DGNS_NO_ERR)
			{
				fn_r = 1;
				PRINTF_ERROR("[DGNS_RX] PKT Check fail\r\n");
			}
			else
			{
				/* Ethrnet_Receive Logic */
				Dgns_Rx_Buf_Proc(d_sdr);	/* DGNS Receive OK -> SPI_TX Msg Put!! */
				
				if ((com_flag & COM_FLAG_DGNS_RX) == COM_FLAG_DGNS_RX)
				{
					mprintf("U%d -> \r\r", p_net_h->w5300_id);
					HEXA_View_new((uint8_t *)"[DGNS_RX] Data Packet", (uint8_t *)d_sdr, sizeof(DGNS_SDR_T), 8);
				}
				PRINTF_DGNS_DBG("[DGNS_RX] DGNS Data Rcv OK -> SPI_TX Msg Put\r\n");
			}
		}
	}	
	
    return fn_r;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Dgns_Sdr_Recv_Proc
|  BRIEF      : Dgns SDR W5300 Chip Receive Function
|  PARAMETERS : p_net_h, buf
|  RETURNS    : fn_r
+----------------------------------------------------------------------------*/
static DGNS_ERR_T Dgns_Sdr_Recv_Proc(NET_INFO_T *p_net_h, uint8_t* buf)
{
	DGNS_ERR_T		fn_r = DGNS_NO_ERR;
	SOCKET_INFO_T*	p_socket_h;
	int32_t 		ret = 0;
	uint16_t		w5300_rx_data_size = 0;
	uint16_t		recv_size;
	uint8_t			s_status;
	uint8_t			mc_group_mac[6];
	uint8_t			rcv_ip[4] = {192,168,0,10};
	uint16_t		udp_port = 0U;

	udp_port = Ethernet_Udp_Port_Get_Proc(p_net_h);

	if ((p_net_h == NULL) || (buf == NULL))
	{
		PRINTF_ERROR("[DGNS_RX] DGNS_SDR PARAM ERROR\r\n");
		fn_r = DGNS_ERR_PARAM;
	}
	else
	{
		p_socket_h = &(p_net_h->socket);
		p_net_h->w5300.socket[DGNS_W5300_SOCKET_NUMBER].recv_size = 0u;
		
		s_status = MW_Get_Sn_SR(p_net_h->io_base_addr, DGNS_W5300_SOCKET_NUMBER);
		
		switch(s_status) {
			case SOCK_UDP:
					/* GET RX DATA LENGTH */
					w5300_rx_data_size = (uint16_t) MW_Get_Sn_RX_RSR(p_socket_h, DGNS_W5300_SOCKET_NUMBER);
					recv_size = w5300_rx_data_size;
		
					/* If the received data is smaller than the data that should be received normally... */
					if (w5300_rx_data_size < sizeof(DGNS_SDR_T))
					{
						fn_r = DGNS_NO_ERR;
						/* What if the size is a few bytes less than zero? */
						if(w5300_rx_data_size != 0U)
						{
							PRINTF_ERROR("[DGNS_RX] What is This Case??? What should i do??? Nothing??? : SDR Rcv Size is %d\n", w5300_rx_data_size);
						}
					}
					/* If the received data is larger than or equal to the data that should be received normally.. */
					else
					{
						if (TRDP_ETH_DATA_BUF_SIZE < recv_size)
						{
							recv_size = TRDP_ETH_DATA_BUF_SIZE;
						}		
						/* READ W5300 H/W RX DATA */
						ret = MW_recvfrom(p_socket_h, DGNS_W5300_SOCKET_NUMBER, buf, recv_size, rcv_ip, (uint16_t *)&udp_port);
						memcpy(&eth_group_ip[0], &rcv_ip[0], 4U);	/* W5300 Data Receive -> receive ip -> group_ip IP Copy.. */
						
						if (SOCK_BUSY == ret)
						{						
							MW_close(p_socket_h, DGNS_W5300_SOCKET_NUMBER);
							p_net_h->w5300.socket[DGNS_W5300_SOCKET_NUMBER].rx_busy_cnt ++;
							fn_r = DGNS_ERR_SOCKET_BUSY;
							PRINTF_ERROR("[DGNS_RX] Rcv SOCK_BUSY\r\n");
						}
						else if (ret < 0)
						{
							MW_close(p_socket_h, DGNS_W5300_SOCKET_NUMBER);
							fn_r = DGNS_ERR_SOCKET_RECEIVE;
							PRINTF_ERROR("[DGNS_RX] RCV ret < 0 \r\n");
						}
						else if (ret == ((int32_t) w5300_rx_data_size))
						{						
							MW_close(p_socket_h, DGNS_W5300_SOCKET_NUMBER);
							fn_r = DGNS_ERR_SOCKET_RECEIVE;
							PRINTF_ERROR("[DGNS_RX] Rcv ret == rx_data_size %02x\r\n", ret);
						}
						/* CHECK PACKET SIZE */
						else if (ret < ((int32_t) sizeof(DGNS_SDR_T)))
						{
							fn_r = DGNS_ERR_SOCKET_RECEIVE;
							PRINTF_ERROR("[DGNS_RX] ret < DGNS_SDR Size -> %02x\r\n", ret);
						}
						else
						{
							p_net_h->w5300.socket[DGNS_W5300_SOCKET_NUMBER].recv_size = (uint16_t) ret;
							PRINTF_DGNS_DBG("[DGNS_RX] Rcv Ok ret -> %d\r\n", ret);
						}
					}
					break;
				case SOCK_CLOSED:
					mc_group_mac[0] = 0x01U;
					mc_group_mac[1] = 0x00U;
					mc_group_mac[2] = 0x5EU;
					mc_group_mac[3] = rcv_ip[1] & 0x7FU;
					mc_group_mac[4] = rcv_ip[2];
					mc_group_mac[5] = rcv_ip[3];	
				
					ret = MW_socket(p_socket_h, DGNS_W5300_SOCKET_NUMBER, Sn_MR_UDP, udp_port, 0x00);
					if (ret != (int32_t) DGNS_W5300_SOCKET_NUMBER)
					{
						//PRINTF_ERROR("U%d:"TRDP_LOG_TAG_ATC_SDR":SOCKET CREATE ERROR: error=%d,sn=%d\n",p_net_h->w5300_id, ret, TRDP_SOC_NUM_PD_SD);
						fn_r = DGNS_ERR_SOCKET_CREATE;
					}
					else
					{
						uint8_t dhar[6];
						MW_Get_Sn_DHAR(p_net_h->io_base_addr, DGNS_W5300_SOCKET_NUMBER, dhar);				
					}
					break;

				default :
					break;
				}
	}
	return fn_r;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Dgns_Sdr_Pkt_Check
|  BRIEF      : Dgns Program Receive Packet Check Function
|  PARAMETERS : p_net_h, d_sdr, standard_size
|  RETURNS    : None
+----------------------------------------------------------------------------*/
DGNS_ERR_T Dgns_Sdr_Pkt_Check(NET_INFO_T *p_net_h, DGNS_SDR_T *d_sdr, uint16_t standard_size)
{
	DGNS_ERR_T		fn_r = DGNS_NO_ERR;
	uint32_t	 	check_crc32, recv_crc32 = 0;
	
	/* Check Packet Size */
	if(p_net_h->w5300.socket[DGNS_W5300_SOCKET_NUMBER].recv_size != standard_size)
	{
		PRINTF_ERROR("[DGNS_RX] recv size pkt Error\r\n");
		fn_r = DGNS_ERR_PKT_SIZE;
	}
	else
	{
		/* Check Crc32 */
		memcpy(&recv_crc32, &d_sdr->crc32_val, 4U);		
		check_crc32 = Csin_update_crc(crc32_init_val_csin, (uint8_t *)d_sdr, sizeof(DGNS_SDR_T) - (uint32_t)4U);

		if(check_crc32 != recv_crc32)	/* Receive CRC32 CALC CRC32 Compare!!! */
		{		
			PRINTF_ERROR("[DGNS_RX] CRC Error Rcv -> %08x,  calc -> %08x\r\n",recv_crc32, check_crc32);
			fn_r = DGNS_ERR_PKT_CRC;
		}
	}	
	return fn_r;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Dgns_Rx_Buf_Proc
|  BRIEF      : Ethernet Rx Buffer Save Function
|  PARAMETERS : data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Dgns_Rx_Buf_Proc(DGNS_SDR_T *data)
{
	memset(&dgns_rx_buf, 0, 120);
	memcpy(dgns_rx_buf, data, sizeof(DGNS_SDR_T));
	Dgns_To_Spi_Msg_Put(dgns_rx_buf);	/* Eth_rx Buffer -> SPI TX Buffer Msg Put!!! */
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : dgns_tx_proc
|  BRIEF      : CPU -> DGNS Ethernet Send SD Data
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void dgns_tx_proc(void)
{
  osStatus_t status;
  uint8_t dgns_buf[512] = {0U,};
  
  for(;;)
  {
	if(eth_init_complete_flag == 1U)	/* Ethernet Init Complete */
	{

	   status = osMessageQueueGet(dgns_MsgQueueHandle, &dgns_buf, NULL, osWaitForever);	/* CPU_SD Data Wait */
	   
	   if(status == osOK)
	   {
		   Cpu_To_Dgns_Sd_Proc(pNETINFO_3_DGNS, dgns_buf);	/* CPU_SD Data -> PC(DGNS) Ethernet Tx */
	   }
	   else
	   {
		   osDelay(1);
	   }
	}
	else	/* Ethernet Init Wait !! */
	{
		osDelay(10);
	}
  }

}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Cpu_To_Dgns_Sd_Proc
|  BRIEF      : CPU -> Dgns Ethernet Send SD Data
|  PARAMETERS : p_net_h, data
|  RETURNS    : fn_r
+----------------------------------------------------------------------------*/
int8_t Cpu_To_Dgns_Sd_Proc(NET_INFO_T *p_net_h, uint8_t *data)
{

	int8_t	fn_r  = 0;

	if(p_net_h == NULL)
	{
		PRINTF_ERROR("[DGNS_TX]CPU_SD_DATA : PARAM ERROR\r\n");
	}
	else
	{
		DGNS_ATC_SD_T*	p_sdp	= NULL; /* DGNS_SD_Data Create */
		
		/* CPU_SD_DATA  Value Initialization */
		memset(&p_sdp[0], 0, sizeof(DGNS_ATC_SD_T));

		/* CPU_SD_DATA Create */
		Cpu_Dgns_Sd_Data_Make(p_sdp, data);

		/* CPU_SD_DATA Send Function */
		Dgns_Sdp_Send(p_net_h,p_sdp);
	}
	return fn_r;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Cpu_Dgns_Sd_Data_Make
|  BRIEF      : CPU -> Dgns Ethernet Send SD Data Make..
|  PARAMETERS : p_net_h, , d, data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Cpu_Dgns_Sd_Data_Make(DGNS_ATC_SD_T *d, uint8_t *data)
{
	uint32_t send_crc = 0U;
	static uint8_t seq = 0U;
#if 1	/* Dgns_Debugging */
	uint8_t i = 0U;

	for(i=0; i< 215; i++)
	{
		data[i] = i;
	}
	
	data[6] = 215U;
	data[7] = 0U;
	data[8] = seq;
	
	send_crc = Csin_update_crc(crc32_init_val_csin, data, 211U);

	data[211] = (DATA08)(send_crc & 0xFF);
	data[212] = (DATA08)((send_crc & 0xFF00) >> 8);
	data[213] = (DATA08)((send_crc & 0xFF0000) >> 16);
	data[214] = (DATA08)((send_crc & 0xFF000000) >> 24);

	dgns_sd_data_size = *(uint16_t*)&data[DGNS_SD_DATA_SIZE];
	memcpy(&d->dgns_sd_data, &data[0], dgns_sd_data_size);
	
	seq++;
	seq %=256U;
#else
	dgns_sd_data_size = *(uint16_t*)&data[DGNS_SD_DATA_SIZE];
	memcpy(&d->dgns_sd_data, &data[DGNS_SD_DATA], dgns_sd_data_size);
#endif

}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Dgns_Sdp_Send
|  BRIEF      : CPU_SD Data -> PC(DGNS) Ethernet Tx W5300 Function
|  PARAMETERS : p_net_h, dgns_data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
static void Dgns_Sdp_Send(NET_INFO_T *p_net_h, DGNS_ATC_SD_T *dgns_data)
{
	int32_t 		ret;
	SOCKET_INFO_T*	p_socket_h;
	uint8_t			send_ip[4] = {0U,};
	
	DATA08 		mc_group_mac[6];
	DATA16		size, sentsize;
	DATA16		udp_port = 0U;
	p_socket_h = &(p_net_h->socket);

	udp_port = Ethernet_Udp_Port_Get_Proc(p_net_h);	
	memcpy(&send_ip[0], &eth_group_ip[0], 4U);	/* Receive IP -> Send IP Copy */

	switch(MW_Get_Sn_SR(p_net_h->io_base_addr, DGNS_W5300_SOCKET_NUMBER))
	{
		case SOCK_UDP :
							size = dgns_sd_data_size;	/* CPU_SD Data Size */
#if 0
							if ((size % 4U) != 0U)
							{
								size += (4U - (size % 4U));
							}
#endif
							sentsize = 0U;

							while(sentsize != size)
							{
								/* Ethernet Send */					
								ret = MW_sendto(p_socket_h, DGNS_W5300_SOCKET_NUMBER, (uint8_t *) &dgns_data[0], (size - sentsize), send_ip, udp_port);
								if(ret < 0)
								{
									PRINTF_ERROR("[DGNS_TX] TRDP_SEND ERROR\r\n");
									break;
								}
								else
								{
									if ((com_flag & COM_FLAG_DGNS_TX) == COM_FLAG_DGNS_TX)
									{
										HEXA_View_new((uint8_t *)"[DGNS_TX] CPU_SD_U15_SEND", &dgns_data[0], dgns_sd_data_size, 8);
									}
									PRINTF_DGNS_DBG("[DGNS_TX] CPU_SDR Data DGNS TX OK\r\n");
								}
								sentsize += (uint16_t) ret; // Don't care SOCKERR_BUSY, because it is zero.
							}
							if (ret >= 0)
							{
							
							}
							break;

		case SOCK_CLOSED:
							mc_group_mac[0] = 0x01U;
							mc_group_mac[1] = 0x00U;
							mc_group_mac[2] = 0x5EU;
							mc_group_mac[3] = send_ip[1] & 0x7FU;
							mc_group_mac[4] = send_ip[2];
							mc_group_mac[5] = send_ip[3];
				
							/* We send UDP packets to the address */
							ret = MW_socket(p_socket_h, DGNS_W5300_SOCKET_NUMBER, Sn_MR_UDP, udp_port, 0x00U);

							if (ret != (int32_t) DGNS_W5300_SOCKET_NUMBER)
							{
								PRINTF_ERROR("[DGNS_TX] TRDP_SOCKET CREATE ERROR\r\n");
							}
							else
							{
								uint8_t dhar[6];
								MW_Get_Sn_DHAR(p_net_h->io_base_addr, DGNS_W5300_SOCKET_NUMBER, dhar);
								PRINTF_DGNS_DBG("[DGNS_TX] TRDP_SOCKET OPEND\r\n");
							}
							break;
		default :
						break;
	}						
}

