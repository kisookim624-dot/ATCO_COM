/*
 * ethernet.c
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
#include "usart.h"
#include "tcms.h"
#include "dgns.h"
#include "ethernet.h"
#include "crc.h"
#include "msg.h"
#include "board.h"
#include "UsrCmdlnp.h"
#include "MemLib.h"
/* Includes End ------------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/
#if (_USE_DHCP)
wiz_NetInfo gWIZNETINFO_U13 = {
    {0x70, 0xB3, 0xD5, 0xDB, 0x69, 0x13}, //mac
    { 10,   0,   1, 136}, // IP
    {255, 255,   0,   0}, // SN
    { 10,   0,   0,   1}, // GW
    { 10,   0,   0,   1}, // DNS
    NETINFO_DHCP
};
wiz_NetInfo gWIZNETINFO_U14 = {
    {0x70, 0xB3, 0xD5, 0xDB, 0x69, 0x14},
    { 10,   0,   1, 137}, // IP
    {255, 255,   0,   0}, // SN
    { 10,   0,   0,   1}, // GW
    { 10,   0,   0,   1}, // DNS
    NETINFO_DHCP
};
#else
wiz_NetInfo gWIZNETINFO_U13 = {
    {0x70, 0xB3, 0xD5, 0xDB, 0x69, 0x13}, //mac
    { 192,   168,   0, 150}, // IP
    {255, 255,   252,   0}, // SN
    { 192,   168,   123,   255}, // GW
    { 10,   0,   0,   1}, // DNS
    NETINFO_STATIC
};
wiz_NetInfo gWIZNETINFO_U14 = {
    {0x70, 0xB3, 0xD5, 0xDB, 0x69, 0x14}, //mac
    { 192,   168,   0, 151}, // IP
    {255, 255,   252,   0}, // SN
    { 192,   168,  123,   255}, // GW
    { 10,   0,   0,   1}, // DNS
    NETINFO_STATIC
};
#endif

wiz_NetInfo gWIZNETINFO_U15 = {
    {0x70, 0xB3, 0xD5, 0xDB, 0x69, 0x15}, //mac
    {192, 168,   0,  152}, // IP
    {255, 255, 252,   0}, // SN
    {192, 168,   123,   255}, // GW
    {10,  0,   0,   1}, // DNS
    NETINFO_STATIC
};
/* Private typedef end -----------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
wiz_NetInfo*	pWIZNETINFO_1_TCMS = &gWIZNETINFO_U13;
wiz_NetInfo*	pWIZNETINFO_2_TCMS = &gWIZNETINFO_U14;
wiz_NetInfo*	pWIZNETINFO_3_DGNS = &gWIZNETINFO_U15;
NET_INFO_T		gNETINFO[NET_INFO_IDX_W5300_CNT];
NET_INFO_T*		pNETINFO_1_TCMS = &gNETINFO[NET_INFO_IDX_1_TCMS];
NET_INFO_T*		pNETINFO_2_TCMS = &gNETINFO[NET_INFO_IDX_2_TCMS];
NET_INFO_T*		pNETINFO_3_DGNS = &gNETINFO[NET_INFO_IDX_3_DGNS];

uint16_t udp_port_set_flag = ATC1_U13_UDP_PORT;
uint16_t eth_port[3] = {0,};
uint8_t eth_dbg_loc = 0U;
uint8_t eth_init_complete_flag;

#if   (_USE_WIZCHIP_CRIS_SEMAPHORE)
osSemaphoreId_t g_wizchip_semaphore_id;
const osSemaphoreAttr_t g_wizchip_bsem_attr = {
  .name = "wizchip_w5300_bsem"
};
#elif (_USE_WIZCHIP_CRIS_VAR)
uint8_t		g_wizchip_cris_var = 0U;
#endif
/* Private variables end ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/
static void Ethernet_Ip_Setting_Proc(uint8_t loc);
uint8_t bsp_eth_init(void);
/* Private function prototypes end -----------------------------------------------*/

void wizchip_cris_enter(void)
{
#if   (_USE_WIZCHIP_CRIS_SEMAPHORE)
	while(osSemaphoreAcquire(g_wizchip_semaphore_id, osWaitForever) != osOK);
	/*
	if (osOK != status)
	{
		//PRINTF_ERROR("Failed to wait mutex: error=%d\n", status);
	}
	*/
#elif (_USE_WIZCHIP_CRIS_VAR)
	while(1U == g_wizchip_cris_var) {
		osDelay(1);
	}
	g_wizchip_cris_var = 1U;
#endif
}

void wizchip_cris_exit(void)
{
#if   (_USE_WIZCHIP_CRIS_SEMAPHORE)
	osStatus status;
	status = osSemaphoreRelease(g_wizchip_semaphore_id);
	if (osOK != status)
	{
		//PRINTF_ERROR("Failed to release mutex: error=%d\n", status);
	}
#elif (_USE_WIZCHIP_CRIS_VAR)
	g_wizchip_cris_var = 0U;
#endif
}

void wizchip_cris_create(void)
{
#if   (_USE_WIZCHIP_CRIS_SEMAPHORE)
	g_wizchip_semaphore_id = osSemaphoreNew(1, 1, &g_wizchip_bsem_attr);
#endif
	MW_reg_wizchip_cris_cbfunc(wizchip_cris_enter, wizchip_cris_exit);
}

#if 0 /* Debuggging */
static void wizchip_wiznetinfo_display(WIZCHIP_IO_ADDRESS_T baseAddr, uint8_t w5300_id, wiz_NetInfo *p_wiznet)
{
	uint8_t		tmpstr[6] = {0, 0, 0, 0, 0, 0};
	wiz_NetInfo	setting;

	memcpy(&setting, p_wiznet, sizeof(wiz_NetInfo));

	MW_ctlnetwork(baseAddr, CN_GET_NETINFO, (void*) &setting);
	MW_ctlwizchip(baseAddr, CW_GET_ID, (void*) tmpstr);

	mprintf("\r\n\r\n==== %s(U%d) NET CONF : %s ====\r\n",
			(char*)tmpstr, w5300_id,
			(setting.dhcp == NETINFO_DHCP)? "DHCP":
			(setting.dhcp == NETINFO_STATIC)? "STATIC":"UNKNOWN");
	mprintf("\tMAC : %02X.%02X.%02X.%02X.%02X.%02X\r\n",
			setting.mac[0], setting.mac[1], setting.mac[2],
			setting.mac[3], setting.mac[4], setting.mac[5]);
	mprintf("\tSIP : %3d.%3d.%3d.%3d\r\n",
			setting.ip[0], setting.ip[1], setting.ip[2], setting.ip[3]);
	mprintf("\tGAR : %3d.%3d.%3d.%3d\r\n",
			setting.gw[0], setting.gw[1], setting.gw[2], setting.gw[3]);
	mprintf("\tSUB : %3d.%3d.%3d.%3d\r\n\r\n",
			setting.sn[0], setting.sn[1], setting.sn[2], setting.sn[3]);
	//PRINTF_DHCP(" DNS : %3d.%3d.%3d.%3d\r\n", setting.dns[0], setting.dns[1], setting.dns[2], setting.dns[3]);
}
#endif

void wizchip_init(void *p_bsp_net_h_param)
{
	u32 i;
#if	(_W5300_NEW_RX_TX_MEM_SIZE_SETTING == 0)
	u8	tx_mem_conf[MAX_SOCK_NUM]; /* for setting TMSR regsiter */
	u8	rx_mem_conf[MAX_SOCK_NUM]; /* for setting RMSR regsiter */
#endif
	wiz_NetInfo*	p_wiznetinfo;
	NET_INFO_T*		p_net_h;
//	SOCKET_INFO_T*	p_socket_h;
#if (_USE_DHCP)
	DHCP_INFO_T*	p_dhcp_h;
#endif

	p_net_h      = (NET_INFO_T *) p_bsp_net_h_param;
	p_wiznetinfo = p_net_h->p_wiznet;
#if (_USE_DHCP)
	p_dhcp_h     = &(p_net_h->dhcp);
#endif

	wiz_NetInfo	setting;

#if (_W5300_NEW_SW_RESET == 0)
	/* initiate w5300 Reset: W5300 SW reset */
  MW_wizchip_sw_reset(p_net_h->io_base_addr); // 210429
#endif

#if	(_W5300_NEW_RX_TX_MEM_SIZE_SETTING)
	/* allocate internal TX/RX Memory of w5300 */
	if (MW_sysinit(p_net_h->io_base_addr, p_net_h->w5300.tx_mem_size, p_net_h->w5300.rx_mem_size) == 0u)
	{
		mprintf("WIZCHIP MEMORY CONFIG ERROR\r\n");
	}
#else
	for (i = 0; i < (u32)MAX_SOCK_NUM; i++)
	{
	  tx_mem_conf[i] = 8;
		rx_mem_conf[i] = 8;
	}

	/* allocate internal TX/RX Memory of w5300 */
	if (MW_sysinit(p_net_h->io_base_addr, tx_mem_conf, rx_mem_conf) == 0u)
	{
    	mprintf("WIZCHIP MEMORY CONFIG ERROR\r\n");
	}
#endif

#if 1
  /* MODE REGISTER */
  if (p_net_h->w5300.mr_reg != 0u)
  {
    MW_Set_MR(p_net_h->io_base_addr, MW_Get_MR(p_net_h->io_base_addr)|(u16)p_net_h->w5300.mr_reg);
  }
  /* SOCKET MODE REGISTER */
  for(i=0; i<MAX_SOCK_NUM; i++)
  {
    if (p_net_h->w5300.socket[i].mr_reg != 0u)
    {
      MW_Set_Sn_MR(p_net_h->io_base_addr, i,
          MW_Get_Sn_MR(p_net_h->io_base_addr, i) | p_net_h->w5300.socket[i].mr_reg);
    }
  }

#if (_USE_UDP_LOOPBACK) && 0
  setSn_MR(TCMS_SOC_NUM_UDP_TEST, getSn_MR(TCMS_SOC_NUM_UDP_TEST) | Sn_MR_MULTI | Sn_MR_MC); /* Multicasting */ // 210517_2, for test
  //PRINTF_NET("Sn_MR(%d) = 0x%04X\r\n", TCMS_SOC_NUM_UDP_TEST, getSn_MR(TCMS_SOC_NUM_UDP_TEST));
  mprintf("Sn_MR(%d) = 0x%04X\r\n", TCMS_SOC_NUM_UDP_TEST, getSn_MR(TCMS_SOC_NUM_UDP_TEST));
#endif
#endif //if 1

  	MW_ctlnetwork(p_net_h->io_base_addr, CN_SET_NETINFO, (void*) p_wiznetinfo);
  	MW_ctlnetwork(p_net_h->io_base_addr, CN_GET_NETINFO, (void*) &setting);

#if 0
	mprintf("MAC: %02X:%02X:%02X:%02X:%02X:%02X\r\n",setting.mac[0],setting.mac[1],setting.mac[2],
		  setting.mac[3],setting.mac[4],setting.mac[5]);
	mprintf("SIP: %d.%d.%d.%d\r\n", setting.ip[0],setting.ip[1],setting.ip[2],setting.ip[3]);
	mprintf("GAR: %d.%d.%d.%d\r\n", setting.gw[0],setting.gw[1],setting.gw[2],setting.gw[3]);
	mprintf("SUB: %d.%d.%d.%d\r\n", setting.sn[0],setting.sn[1],setting.sn[2],setting.sn[3]);
	mprintf("DNS: %d.%d.%d.%d\r\n", setting.dns[0],setting.dns[1],setting.dns[2],setting.dns[3]);
	mprintf("======================\r\n");
#endif
	MW_Set_IMR(p_net_h->io_base_addr, (0xF0FF));	/* Interrupt mask register */
#if (_USE_DHCP)
/*
    1. Initialize the DHCP using DHCP_init()
    2. call callback function using reg_dhcp_cbfunc()
    3. loop the DHCP_run() untill the return value of DHCP_run() will be DHCP_IP_LEASED.
       If the return value is DHCP_IP_FAILED, you can process that is the timeout by counting.
*/

  /* DHCP client Initialization */
  if (p_wiznetinfo->dhcp == NETINFO_DHCP)
  {
    /* you should be set SHAR before call this function. */
    MW_DHCP_init(p_dhcp_h, TRDP_SOC_NUM_DHCP, (uint8_t *) p_net_h->p_rx_buffer[TRDP_SOC_NUM_DHCP]);
    /* if you want different action instead default ip assign, update, conflict. */
    /* if cbfunc == 0, act as default. */
    MW_reg_dhcp_cbfunc(p_dhcp_h, wizchip_dhcp_ip_assign, wizchip_dhcp_ip_update, wizchip_dhcp_ip_conflict);

    p_net_h->run_user_applications = __FALSE; // flag for running user's code

#if defined(DEBUG)
    p_dhcp_h->dhcp_ip_assign_start_time = HAL_GetTick();
#endif
  }
  else // Static
  {
    p_net_h->run_user_applications = __TRUE;	// flag for running user's code
  }
#else
	p_net_h->run_user_applications = __TRUE;	// flag for running user's code
#endif

	// setting timeout
	MW_Set_RCR(p_net_h->io_base_addr, (2u));		// retry_cnt
	MW_Set_RTR(p_net_h->io_base_addr, 1000u);	// 100ms, time_100us

//	MW_Set_RCR(p_net_h->io_base_addr, (4u));		// retry_cnt
//	MW_Set_RTR(p_net_h->io_base_addr, 100u);	// 100ms, time_100us
}

/*----------------------------------------------------------------------------------
|  FUNCTIONS  : ethernet_init
|  BRIEF      : W5300 Ethernet Init Function
|  PARAMETERS : None
|  RETURNS    : fn_r
+-----------------------------------------------------------------------------------*/
int8_t ethernet_init()
{
	int8_t	fn_r = 0;

	wizchip_cris_create();
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET);   // GPIO OUTPUT HIGH

	return fn_r;
}
/*----------------------------------------------------------------------------------
|  FUNCTIONS  : bsp_eth_init
|  BRIEF      : COM LOC RX -> W5300 IP Setting -> bsp_eth Initialization Function
|  PARAMETERS : None
|  RETURNS    : eth_init_complete_flag
+-----------------------------------------------------------------------------------*/
uint8_t bsp_eth_init(void)
{
	uint8_t eth_init_complete_flag = 0U;
	
	ethernet_init();
	dgns_ethernet_init();
	trdp_ethernet_init();
	
	eth_init_complete_flag = 1U;
	mprintf("[ETH] Initialization Complete\r\n");
	
	return eth_init_complete_flag;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Ethernet_Ip_Setting_Proc
|  BRIEF      : COM LOC RX -> W5300 IP Setting Function
|  PARAMETERS : loc(1: ATC1_COM, 2: ATC2_COM)
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Ethernet_Ip_Setting_Proc(uint8_t loc)
{
	if(loc == ATC1_COM_ID)
	{
		/* ATC#1 IP Setting */
		gWIZNETINFO_U13.ip[3] = 150;		
		gWIZNETINFO_U14.ip[3] = 151;		
		gWIZNETINFO_U15.ip[3] = 20;
		/* ATC#1 UDP_PORT Setting */
		eth_port[0] = ATC1_U13_UDP_PORT;
		eth_port[1] = ATC1_U14_UDP_PORT;
		eth_port[2] = ATC1_U15_UDP_PORT;
	}
	else if(loc == ATC2_COM_ID)
	{
		/* ATC#2 IP Setting */
		gWIZNETINFO_U13.ip[3] = 160;		
		gWIZNETINFO_U14.ip[3] = 161;		
		gWIZNETINFO_U15.ip[3] = 21;
		/* ATC#2 MAC Setting */
		gWIZNETINFO_U13.mac[5] = 0x23;
		gWIZNETINFO_U14.mac[5] = 0x24;
		gWIZNETINFO_U15.mac[5] = 0x25;
		/* ATC#2 UDP_PORT Setting */
		eth_port[0] = ATC2_U13_UDP_PORT;
		eth_port[1] = ATC2_U14_UDP_PORT;
		eth_port[2] = ATC2_U15_UDP_PORT;
	}
	eth_dbg_loc = loc;	/* Debugging Eth Location variable */

}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Ethernet_Udp_Port_Get_Proc
|  BRIEF      : W5300 Send or Receive UDP PORT Setting Function
|  PARAMETERS : p_net_h
|  RETURNS    : eth_udp_portflag
+----------------------------------------------------------------------------*/
uint16_t Ethernet_Udp_Port_Get_Proc(NET_INFO_T *p_net_h)
{
	DATA16 eth_udp_portflag = 0U;

	if(p_net_h->w5300_id == W5300_ID_1_TCMS)
	{
		eth_udp_portflag = eth_port[0];
	}
	else if(p_net_h->w5300_id == W5300_ID_2_TCMS)
	{
		eth_udp_portflag = eth_port[1];
	}
	else if(p_net_h->w5300_id == W5300_ID_3_DGNS)
	{
		eth_udp_portflag = eth_port[2];
	}

	return 	eth_udp_portflag;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : ethernet_rx_proc
|  BRIEF      : TCMS SDR Data -> ATC_COM(200ms period) Ethernet Rx Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void ethernet_rx_proc(void)
{

  DATA08 board_loc_flag = 0U;
  DATA08 eth_init_completeflag = 0U;
	
 for(;;)
 {
 	/* Board Location Not Used... */
 	if(board_loc_flag == 0U)
 	{
 		board_loc_flag = Get_board_location();
#if 0	/* Ethernet Single_Board Test ID Setting.. */
 		board_loc_flag = ATC1_COM_ID;
#endif
 		osDelay(10);
 	}
 	/* IP Setting, Ethernet Init gogo!! */
 	else if(eth_init_completeflag == 0U)
 	{
 		Ethernet_Ip_Setting_Proc(board_loc_flag);	/* Ethernet IP Setting */
 		eth_init_completeflag = bsp_eth_init();		/* Ethernet Init */
	}
	/* Ethernet RX Logic */
	if(eth_init_completeflag == 1U)
	{
		/* TCMS_SDR Data Ethernet Receive */
		if(eth_init_complete_flag == 0U) eth_init_complete_flag = 1U;
		Tcms_Process();
		//test dgns_rx Annotation Processing...
		//Dgns_Process();
		osDelay(10);
	}
 }
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : UsrCmd_Eth_IP
|  BRIEF      : Ethernet IP, PORT Information Command Function
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void UsrCmd_Eth_IP(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	Printf("\r\n*********** Ethernet Information START haha ***********\r\n");
	if(eth_dbg_loc == ATC1_COM_ID)
	{
		Printf("[ETH] Location -> ATC#1_COM\r\n");
		
	}
	else if(eth_dbg_loc == ATC2_COM_ID)
	{
		Printf("[ETH] Location -> ATC#2_COM\r\n");
	}
	else
	{
		Printf("[ETH] Location -> LOC Not Setting\r\n");
	}	
	Printf("[ETH_U13] UDP PORT -> %d IP -> %d %d %d %d\r\n",eth_port[0],gWIZNETINFO_U13.ip[0],gWIZNETINFO_U13.ip[1],gWIZNETINFO_U13.ip[2],gWIZNETINFO_U13.ip[3]);
	Printf("[ETH_U14] UDP PORT -> %d IP -> %d %d %d %d\r\n",eth_port[1],gWIZNETINFO_U14.ip[0],gWIZNETINFO_U14.ip[1],gWIZNETINFO_U14.ip[2],gWIZNETINFO_U14.ip[3]);
	Printf("[ETH_U15] UDP PORT -> %d IP -> %d %d %d %d\r\n",eth_port[2],gWIZNETINFO_U15.ip[0],gWIZNETINFO_U15.ip[1],gWIZNETINFO_U15.ip[2],gWIZNETINFO_U15.ip[3]);
	Printf("*********** Ethernet Information END haha ***********\r\n");
}



