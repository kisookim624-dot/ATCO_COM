#ifndef _APP_RS232_H_
#define _APP_RS232_H_

#include "project_def.h"
#include "CSIN_TYPE.h"
#include "cmsis_os.h"
#include "cmsis_os2.h"



extern osThreadId_t rs232Handle;

#ifdef DEBUG

#ifdef _USE_FW_UPDATE_BY_RS232

#define UART1_GET_BUF_MAX	2U*1024U  // uart rx buffer size


#define DEBUG_MODE     		0x01
#define UPDATE_MODE    		0x02
#define Update_Expire_Time	30000U	/* 30�� �� �����?���?��ȯ */
#define DBG_RX_CMPT_CNT		20U		/* ms */

#define FWDN_MAIN_OP_SWVER       0x01    	/* SW ��������Ȯ�� */
#define FWDN_MAIN_OP_UPDATE      0x02    	/* ������Ʈ ���α׷����� �������̽� */
#define MAIN_OP_RES_UPADTE 		 0x0F        /* ������Ʈ ���� ��ȣ */
#define MAIN_OP_BLOCK_SIZE_ERR   0xFA        /* Block Size Error */
#define MAIN_OP_ID_ERR           0xFB        /* Network ID Error */
#define MAIN_OP_OPCODE_ERR       0xFC        /* Opcode or Sub-Opcode Error */
#define MAIN_OP_MEMORY_ERR       0xFD        /* Memory Read or Write Error */
#define MAIN_OP_CRC_ERR          0xFE        /* CRC Error */
#define MAIN_OP_SIZE_ERR         0xFF        /* Size Error */

#define SUB_OP_UPDATE_START      0x01
#define SUB_OP_UPDATE_PROCESS    0x02
#define SUB_OP_UPDATE_EXCEPTION  0x03
#define SUB_OP_UPDATE_STOP   	 0x04

#define BLOCK_RES_OK             0x01
#define BLOCK_RES_FAIL			 0x02

#define POS_NET_ID1				 0x00
#define POS_NET_ID2				 0x01
#define POS_NET_ID3              0x02
#define POS_NET_ID4				 0x03
#define POS_OP_CODE				 0x04
#define POS_SUB_OPCODE			 0x05
#define POS_LEN_LOW				 0x06
#define POS_LEN_HIGH			 0x07

#define DEBUG_TSK_ON			 0x0001U
#endif	// _USE_FW_UPDATE_BY_RS232


/* Buffer size of debug Rx to use */
enum E_DBG_BUF_SIZE
{
#ifdef _USE_FW_UPDATE_BY_RS232
	SizeOfDBGRxBuf	= 1280U
#else
	SizeOfDBGRxBuf	= 256U
#endif
};

typedef enum eComBridgeMode_tag
{
	DBGToMCU	= 0,
	DBGToModem	= 1,
	DBGToGPS    = 2,
}eComBridgeMode;

#ifdef _USE_FW_UPDATE_BY_RS232
enum E_RS232_BUF_SIZE
{
	SizeOfRS232TxBuf	= 1280U,
	SizeOfRS232RxBuf	= 1280U
};
#endif

#ifdef _USE_FW_UPDATE_BY_RS232
typedef struct
{
  	uint8_t Code_C;
  	uint8_t Code_S;
    uint8_t Code_I;
    uint8_t Code_N;
	uint8_t OpCode;
	uint8_t Sub_OpCode;
  	uint8_t	length_L;
    uint8_t length_H;
}tUpdate_Head;


typedef struct
{
  	tUpdate_Head	head;
	uint8_t	    crc32[4];
}tUpdate_RxData_General;

typedef struct
{
  	tUpdate_Head	head;
	uint8_t 	curr_block_L;
	uint8_t 	curr_block_h;
	uint8_t 	total_block_L;
	uint8_t 	total_block_h;
	uint8_t     block_size_L;
	uint8_t	    block_size_h;
	uint8_t 	data[1024U];
	uint8_t	    crc32[4];
}tUpdate_RxData_Download;
typedef struct _sRingBufParm_tag
{
  DATA08 *DataBufp;
  DATA32 BufLen;	
  DATA32 WrIdx;
  DATA32 RdIdx;
  DATA32 GetTout;

  DATA32 WrCnt;
  DATA32 WrBusy;	
 
}sRingBufParm;

#endif	// _USE_FW_UPDATE_BY_RS232

extern sRingBufParm stUart1RxBuf;
extern osEventFlagsId_t dbg_evtHandle;
extern DATA16 Update_Expire_Timer;

extern void rs232_task_process(void);
extern void SetDBGBridgeMode(eComBridgeMode mode );
extern void DBGPushData(uint8_t ch);
extern void DBGRevTimeOut(void);
extern eComBridgeMode GetDBGBridgeMode(void);
extern int8_t tskDBG_Init(void);


#endif /* DEBUG */

#endif	// _APP_RS232_H_



