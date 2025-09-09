/* ------------------------------- Includes ----------------------------------*/
//#define osObjectsPublic                     // define objects in main module
#include "project_def.h"
#include "stm32f746xx.h"
#include "CSIN_TYPE.h"
#include "app_rs232.h"
#include "UsrCmdlnp.h"
#include "MemLib.h"
#include "usart.h"
#include "CRC.h"
#include "cmsis_os.h"
#include "cmsis_os2.h"

eComBridgeMode DBGBridgeMode = DBGToMCU;

/* ------------------------------- Private macro -----------------------------*/

/* ------------------------------- Public variables --------------------------*/

DATA08 dbg_bufRx[SizeOfDBGRxBuf];

uint8_t gUart1GetBuf[UART1_GET_BUF_MAX]; // dbg_fwdn // uart rx buffer
sRingBufParm stUart1RxBuf={
	(uint8_t *)&gUart1GetBuf[0], sizeof(gUart1GetBuf), 0u, 0u, 0u };

#ifdef _USE_FW_UPDATE_BY_RS232
tUpdate_Head Update_Check_buf;
tUpdate_RxData_General	Update_General_RxData;
tUpdate_RxData_Download	Update_Download_RxData;
DATA16 Update_Expire_Timer = 0U;

DATA08 tMode = DEBUG_MODE;
uint8_t	dbg_rx_ing = 0; // Has Uart Rx Data
PRIVATE CNT32	dbg_cntRx = 0U;
#endif	// _USE_FW_UPDATE_BY_RS232




/* ------------------------------- Public functions --------------------------*/
static uint8_t DBGRevData(uint8_t *ch);
static void DBGInitRevData(void);
/* ------------------------------- Public functions --------------------------*/
#ifdef _USE_FW_UPDATE_BY_RS232

DATA08 *RS232_Get_AddrOfRx(void)
{
	return &dbg_bufRx[0];
}

unsigned int CRC_Get_CRC32(unsigned int crc_accum, unsigned char *data_blk_ptr, unsigned int data_blk_size)
{
	return update_crc(crc_accum, data_blk_ptr, data_blk_size);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS	: General_Data_Verify
|  BRIEF		: It checks the CRC of general data received from DGNS.
|
|  PARAMETERS	: RS232 Receive Data
|  RETURNS 		: Success, Fail
|  ETC. 		: -
+----------------------------------------------------------------------------*/
eRESULT General_Data_Verify(tUpdate_RxData_General *pRxdata)
{
	uint32_t	cal_crc32 = 0U, rcv_crc32 = 0U;
	uint16_t	length = 0U;
	eRESULT		result = FAILED;

	/* ���Ź��� �������� ����� Ȯ���Ѱ�... */
	length = ((uint16_t)pRxdata->head.length_H) << 8U;
	length |= (uint16_t)pRxdata->head.length_L;

	rcv_crc32 = (pRxdata->crc32[3] << 24) | (pRxdata->crc32[2] << 16) | (pRxdata->crc32[1] << 8) | (pRxdata->crc32[0] & 0xFF);

	cal_crc32 = CRC_Get_CRC32(0xFFFFFFFFU, (uint8_t *)pRxdata, (uint32_t)(length-4)); /* Calculate CRC */

	if(rcv_crc32 == cal_crc32)
	{
		result = SUCCEEDED;
	}

#ifdef DEBUG_LOG_STR
	if (FAILED == result) {
		FWDN_ELOG("CRCERR,DS=%d,RC=%08X,CC=%08X:", length, rcv_crc32, cal_crc32);
	}
#endif
	return result;
}


#endif	// _USE_FW_UPDATE_BY_RS232
/* Debug Task */
void rs232_task_process(void)
{	
  osStatus_t evt;
  void 	(*Send)(uint8_t *data, uint32_t size);
  void 	(*Printf)(const CHAR08 *format, ...);
  SIZE32	nDBGRxBufSize = (SIZE32)SizeOfDBGRxBuf;

  for(;;)
  {
	evt = osEventFlagsWait(dbg_evtHandle, 0x0001U, osFlagsWaitAny, osWaitForever);
	if((evt & DEBUG_TSK_ON) == DEBUG_TSK_ON)
	{
		Send = &Bsp_USART1_Send;
		Printf = &mprintf;

		while(DBGRevData(&dbg_bufRx[dbg_cntRx])!= 0u)
		{
			dbg_cntRx++;
		}

		if(GetDBGBridgeMode() != DBGToMCU)
		{
			if( dbg_bufRx[0] == 0x1BU )
			{
				SetDBGBridgeMode(DBGToMCU);
			}
			
			dbg_cntRx = 0u;
			Memory08_Set(&dbg_bufRx[0], 0, nDBGRxBufSize);
		}
		else
		{
		    if((Update_Expire_Timer == 0U) && (tMode == UPDATE_MODE))
			{
				tMode = DEBUG_MODE;
			}
			
            switch(tMode)
            {
                case DEBUG_MODE:
        			if ((dbg_cntRx > 0U) && (dbg_cntRx < (CNT32)SizeOfDBGRxBuf))
        			{
        				if(UsrCmd_Parse_Input(dbg_bufRx, &dbg_cntRx, Send, Printf) == UsrCOMMAND)
        				{
        					UsrCmd_Parse_Command(dbg_bufRx, dbg_cntRx, Printf);
        					dbg_cntRx = 0U;
        					Memory08_Set(&dbg_bufRx[0], 0, nDBGRxBufSize);
        				}
        			}
                    break;       
            }

		}
#ifdef RING_BUFF_DISABLE
		DBGInitRevData();
#endif
     }
  }
}

void SetDBGBridgeMode(eComBridgeMode mode )
{
	DBGBridgeMode = mode;
}

eComBridgeMode GetDBGBridgeMode( void )
{
	return (DBGBridgeMode);
}

void DBGInitRevData(void)
{
	BUF_InitCount(&stUart1RxBuf);
}

uint8_t DBGRevData(uint8_t *ch)
{
	return((uint8_t)BUF_GetData(&stUart1RxBuf, ch));
}

void DBGPushData(uint8_t ch)
{
	BUF_SetData(&stUart1RxBuf,ch , 10U);
}

void DBGRevTimeOut(void)
{
	if(BUF_CalTimeOut(&stUart1RxBuf) == 1u)
	{
		osEventFlagsSet(dbg_evtHandle, DEBUG_TSK_ON);
	}
}



