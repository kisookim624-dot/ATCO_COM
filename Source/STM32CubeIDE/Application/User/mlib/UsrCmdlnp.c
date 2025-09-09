/*****************************************************************************
 * Filename:	UserCmdInp.c												 *
 *																			 *
 * Author:		LWG													 		 *
 * 				CSIN TECH		Bucheon-si, South Korea						 *
 * 																			 *
 * Datum:		2022 .02 . 18												 *
 *																			 *
 * Description:	ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½ï¿½ï¿½ ï¿½Ü¼ï¿½ ï¿½ï¿½É¾ï¿?Ã³ï¿½ï¿½					 				 *
 *																			 *
 * CPU : STM32F7															 *
 *																			 *
 ****************************************************************************/

/* ------------------------------- Includes ----------------------------------*/
#include "project_def.h"
#include <stdio.h>                      /* Standard I/O .h-file               */
#include <ctype.h>                      /* Character functions                */
#include <string.h>                     /* String and memory functions        */
#include <time.h>                     
#include "UsrCmdlnp.h"
#include "app_rs232.h"
#include "stm32f7xx_hal.h"
#include "MemLib.h"
#include "StrLib.h"
#include "board.h"
#include "ethernet.h"
#include "app_debug.h"
#include "usart.h"
#include "app_spi.h"
#include "app_acc.h"
#include "can.h"
#include "ethernet.h"
#include "i2c.h"
#include "dgns.h"
#include "tcms.h"
/* ------------------------------- Includes End ------------------------------*/

/* ------------------------------- Private typedef ---------------------------*/


/* ------------------------------- Private typedef End -----------------------*/
/* ------------------------------- Private define ----------------------------*/
/* ------------------------------- Private define End ------------------------*/
/* ------------------------------- Private macro -----------------------------*/
/* ------------------------------- Private macro End -------------------------*/
/* ------------------------------- Private variables -------------------------*/
typeUsrInpCmd	UsrInpCmd;
PRIVATE ATOZ	szPrompt  = "CSIN TECH>";


/* ------------------------------- Private variables End ---------------------*/
/* ------------------------------- Public variables --------------------------*/
/* ------------------------------- Public variables End ----------------------*/
/* ------------------------------- Private function prototypes ---------------*/
static void	Send_ClearLine(void (*Send)(DATA08 data[], SIZE32 size));
static void	Send_PrevCmdLine(void (*Send)(DATA08 data[], SIZE32 size), void (*Printf)(const CHAR08 format[], ...));
static eUsrCmdType UsrCmd_Process_DirectionKey(DATA08 pBuf[],
							CNT32 *pCnt,
							void (*Send)(DATA08 data[], SIZE32 size),
							void (*Printf)(const CHAR08 format[], ...),
							DATA08 bufEcho[],
							SIZE32 *psizeEcho);
static void UsrCmd_Process_UpKey(DATA08 pBuf[], 
					CNT32 *pCnt, 
					void (*Send)(DATA08 data[], SIZE32 size), 
					void (*Printf)(const CHAR08 format[], ...), 
					DATA08 bufEcho []);
static void UsrCmd_Process_DownKey(DATA08 pBuf[], 
						CNT32 *pCnt, 
						void (*Send)(DATA08 data[], SIZE32 size), 
						void (*Printf)(const CHAR08 format[], ...), 
						DATA08 bufEcho[]);
static eUsrCmdType	UsrCmd_Process_LastChar(DATA08 pBuf[], 
						CNT32 *pCnt, 
						void (*Send)(DATA08 data[], SIZE32 size), 
						void (*Printf)(const CHAR08 format[], ...), 
						DATA08 bufEcho[], 
						SIZE32 *psizeEcho);
static void UsrCmd_Help(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
static void UsrCmd_Version(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
static void UsrCmd_History(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
void UsrCmd_DBG(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
void UsrCmd_COM(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
void UsrCmd_ACC(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
void UsrCmd_CAN_break_cnt_set(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);
void UsrCmd_TASK_MON(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg);


const typeCMD	UsrInpCMD[] =
	{
		{"HELP",		UsrCmd_Help},
		{"VER",			UsrCmd_Version},
		{"DBG",			UsrCmd_DBG},
		{"COM", 		UsrCmd_COM},
		{"ACC",			UsrCmd_ACC},
		{"ETHINFO",		UsrCmd_Eth_IP},
		{"TASKMON",		UsrCmd_TASK_MON},
        {"CMDHIS",		UsrCmd_History},
        {"BP",			UsrCmd_CAN_break_cnt_set},
/* END */
		{NULL, NULL}
	};
uint16_t dbg_flag;
uint16_t com_flag;
/* ------------------------------- Private function prototypes End -----------*/


/* ------------------------------- Public functions --------------------------*/
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Help
|  BRIEF         : ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½É¾ï¿?ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿?
|  PARAMETERS    : ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½É¾ï¿?ï¿½ï¿½ï¿½Ú¿ï¿½
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_Help(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	Printf("\r\n*********** Help Information START haha ***********");
	
	Printf("\n--KEY :\n");
	Printf("ESC  : User command input mode (Log output off)\n");
	Printf("UP   : History up\n");
	Printf("DOWN : History down\n");

	Printf("\n--Common :\n");
	
	Printf("1) HELP\r\n");
	Printf("2) VER\r\n");
	Printf("3) DBG [ERROR|	I2C  |  CAN  |  SPI  |  TCMS  |	DGNS]\r\n");
	Printf("4) COM [CANTX|	CANRX|	SPITX|	SPIRX|	TCMSTX|	DGNSTX|	TCMSRX|	 DGNSRX|  485TX]\r\n");
	Printf("5) ACC [1|2|3|4|5]\r\n");	// test
	Printf("6) ETHINFO  : Ethernet IP,PORT Information Commend\r\n");
	Printf("7) TASKMON  : Task Monitering Commend\r\n");
	Printf("8) CMDHIS   : History Commend\r\n");
	
	Printf("*********** Help Information END haha ***********\r\n");
}

void BootLogDisp(void)
{
	mprintf("\r\n*********** Start Program ***********\r\n");
	mprintf("[Product Information]\r\n");	
	mprintf("Product : %s\r\n", PRODUCT_NAME);
	mprintf("Project : %s\r\n", PROJECT_NAME);	
	mprintf("Version : %d.%02d\r\n", VERSION_MAJOR, VERSION_MINOR);
	mprintf("Date : %s %s\r\n", __DATE__, __TIME__);
	mprintf("\r\n");
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Parse_Input
|  BRIEF         : ï¿½Ô·Âµï¿½ ï¿½ï¿½ï¿½Ú¿ï¿½ ï¿½Ð¼ï¿½
|  PARAMETERS    : ï¿½Ô·Âµï¿½ ï¿½ï¿½ï¿½Ú¿ï¿½
|  RETURNS       : ï¿½Ô·Âµï¿½ ï¿½ï¿½ï¿½Ú¿ï¿½ Å¸ï¿½ï¿½
+----------------------------------------------------------------------------*/
eUsrCmdType	UsrCmd_Parse_Input(DATA08 pBuf[], CNT32 *pCnt, void (*Send)(DATA08 data[], SIZE32 size), void (*Printf)(const CHAR08 format[], ...))
{
	DATA08 			bufEcho[5];
    SIZE32 			sizeEcho = 0U;
	eUsrCmdType 	eInpType;

  /* Find Direction Arrow Key Code */
  if( (*pCnt > 2U) && 
	(pBuf[*pCnt - 3U] == 0x1BU) && 
	(pBuf[*pCnt - 2U] == 0x5BU))
  {
		eInpType = UsrCmd_Process_DirectionKey(pBuf, pCnt, Send, Printf, bufEcho, &sizeEcho);
  }
	else
	{
	  bufEcho[4] = pBuf[*pCnt - 1U];
		eInpType = UsrCmd_Process_LastChar(pBuf, pCnt, Send, Printf, bufEcho, &sizeEcho);
	}

	if(sizeEcho > 0U)
	{
		Send(bufEcho, sizeEcho);
	}

	return eInpType;
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Parse_Command
|  BRIEF         : ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½É¾ï¿?ï¿½ï¿½ï¿½Ú¿ï¿½ Ã³ï¿½ï¿½
|  PARAMETERS    : ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½É¾ï¿?ï¿½ï¿½ï¿½Ú¿ï¿½
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void	UsrCmd_Parse_Command(DATA08 pBuf[], CNT32 cnt, void (*Printf)(const CHAR08 format[], ...))
{
	IDX32			idx;
	ATOZ			szNext = NULL;
	ATOZ			szCmd = NULL;

	NBR32		NbrOfCmd = (sizeof(UsrInpCMD) / sizeof(typeCMD));

	Memory08_Set(UsrInpCmd.buf[UsrInpCmd.inpCmd], 0, SizeOfUsrCmdBuf);
	Memory08_Copy(UsrInpCmd.buf[UsrInpCmd.inpCmd], pBuf, cnt);
	Memory08_Set(UsrInpCmd.bufTmp, 0, SizeOfUsrCmdBuf);
	Memory08_Copy(UsrInpCmd.bufTmp, pBuf, cnt);

	String_Cnvt_ToUpper((CHAR08*)&UsrInpCmd.bufTmp[0]);

	szCmd = String_Assort_Word((CHAR08*)&UsrInpCmd.bufTmp[0], &szNext);
	
	if(*szCmd != '\0')
	{
		for(idx = 0U; idx < NbrOfCmd; idx++)
		{
			if((UsrInpCMD[idx].szCmd[0] != (char) NULL) && (UsrInpCMD[idx].pFuncCmd != (char) NULL))
			{
				if(String_Cmpr_CaseInsens(&UsrInpCMD[idx].szCmd[0], szCmd) == 0)
				{
					UsrInpCmd.inpCmd++;
					if(UsrInpCmd.inpCmd >= NbrOfUsrCmdBuf)
					{
						UsrInpCmd.inpCmd = 0U;
					}
					UsrInpCmd.outCmd = UsrInpCmd.inpCmd;

					if(UsrInpCmd.nbrOfCurrCmd < NbrOfUsrCmdBuf)
					{
						UsrInpCmd.nbrOfCurrCmd++;
					}
					
					UsrInpCMD[idx].pFuncCmd(Printf, szNext);
					break;
				}
			}
		}

		if(idx == NbrOfCmd)
		{
			Printf("%s is not Command\r\n", szCmd);
		}
	}
	
	Printf("%s", szPrompt);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Version
|  BRIEF         : S/W ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿?
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_Version(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{

	Printf("\r\n*********** Version Information START haha ***********\r\n");
	Printf("PROJECT ->  %s\r\n", PROJECT_NAME);
	Printf("PRODUCT -> %s\r\n", PRODUCT_NAME);
	Printf("VERSION -> %d.%02d\r\n", VERSION_MAJOR, VERSION_MINOR);
	Printf("BUILD DATE -> %s %s\r\n", BUILD_DATE, BUILD_TIME);

	if(Com_Id_Setting_Flag == ATC1_COM_ID)
	{
		Printf("B/D ID -> ATC#1_COM ");
	}
	else if(Com_Id_Setting_Flag == ATC2_COM_ID)
	{
		Printf("B/D ID -> ATC#2_COM");	
	}
	else if(Com_Id_Setting_Flag == ATO_COM_ID)
	{
		Printf("B/D ID -> ATO_COM");	
	}
	else
	{
		Printf("B/D ID -> COM_ID No Setting\r\n");	
	}
	
	Printf("\r\n*********** Version Information END haha ***********\r\n");
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_History
|  BRIEF         : ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½É¾ï¿?ï¿½Ì·ï¿½ ï¿½ï¿½ï¿?
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_History(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	IDX32		idx;

	for(idx = 0U; idx < NbrOfUsrCmdBuf; idx++)
	{		
		Printf("%d : ", idx);
		Printf("%s\n", &UsrInpCmd.buf[idx][0]);
	}
	Printf("InputIndex = %d, OutputIndex = %d\n", UsrInpCmd.inpCmd, UsrInpCmd.outCmd);
}

/* Debug functions End -------------------------------------------------------*/
/* ------------------------------- Public functions End ----------------------*/
/* ------------------------------- Private functions -------------------------*/

uint8_t		dbg_save_flag = 0U;
uint8_t		dbg_save_spi1_disp = 0;
uint8_t		dbg_save_spi2_disp = 0;
uint8_t		dbg_save_spi4_disp = 0;
uint8_t		dbg_save_spi5_disp = 0;
uint16_t	dbg_save_dbg_flag = 0;
uint8_t 	dbg_save_dbg_log;
eONOFF		dbg_save_Log_Save_Msg = OFF;
eONOFF		dbg_save_DGNS_RxMon = OFF;
eONOFF		dbg_save_DGNS_TxMon = OFF;


/*---------------------------------------------------------------------------
|  FUNCTIONS     : UserCmd_DBG_Flag_Save
|  BRIEF         : ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½Î±ï¿½ ï¿½ï¿½ï¿?ï¿½Ã·ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UserCmd_DBG_Flag_Save(void)
{
#if 0
	dbg_save_spi1_disp = spi1_disp;
	dbg_save_spi2_disp = spi2_disp;
	dbg_save_spi4_disp = spi4_disp;
	dbg_save_spi5_disp = spi5_disp;
	dbg_save_dbg_flag  = dbg_flag;
	dbg_save_dbg_log   = dbg_log;
	dbg_save_Log_Save_Msg = Log_Save_Msg;
	dbg_save_DGNS_RxMon   = DGNS_RxMon;
	dbg_save_DGNS_TxMon   = DGNS_TxMon;
#endif
}
void	UserCmd_All_Clear(void)
{
#if 0
	spi1_disp = 0;
	spi2_disp = 0;
	spi4_disp = 0;
	spi5_disp = 0;

	dbg_flag = 0U;
	dbg_log = 0U;
	Log_Save_Msg = OFF;
	DGNS_RxMon = OFF;
	DGNS_TxMon = OFF;
#endif
}
void UserCmd_DBG_Flag_Restore(void)
{
#if 0
	spi1_disp = dbg_save_spi1_disp;
	spi2_disp = dbg_save_spi2_disp;
	spi4_disp = dbg_save_spi4_disp;
	spi5_disp = dbg_save_spi5_disp;
	dbg_flag  = dbg_save_dbg_flag;
	dbg_log   = dbg_save_dbg_log;
	Log_Save_Msg = dbg_save_Log_Save_Msg;
	DGNS_RxMon   = dbg_save_DGNS_RxMon;
	DGNS_TxMon   = dbg_save_DGNS_TxMon;
#endif
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : Send_ClearLine
|  BRIEF         :
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
PRIVATE void Send_ClearLine(void (*Send)(DATA08 data[], SIZE32 size))
{
	DATA08 			bufEcho[5];
    SIZE32 			sizeEcho = 0U;

    bufEcho[0] = 0x1BU;
    bufEcho[1] = 0x5BU;
    bufEcho[2] = 0x32U;
    bufEcho[3] = 'K';
    sizeEcho = 4U;

	Send(bufEcho, sizeEcho);
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : Send_PrevCmdLine
|  BRIEF         :
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
PRIVATE void Send_PrevCmdLine(void (*Send)(DATA08 data[], SIZE32 size),
				void (*Printf)(const CHAR08 format[], ...))
{
	Printf("\r");
	Send_ClearLine(Send);
	Printf("%s", szPrompt);	
	Printf("%s", UsrInpCmd.buf[UsrInpCmd.outCmd]);
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Process_DirectionKey
|  BRIEF         : Direction Key Processing
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
PRIVATE eUsrCmdType UsrCmd_Process_DirectionKey(DATA08 pBuf[],
							CNT32 *pCnt,
							void (*Send)(DATA08 data[], SIZE32 size),
							void (*Printf)(const CHAR08 format[], ...),
							DATA08 bufEcho[],
							SIZE32 *psizeEcho)
{
	switch(pBuf[*pCnt - 1U])
	{
		/* Up Key */
		case (DATA08)DIRECTION_UP:
			*pCnt -= 3U;
			UsrCmd_Process_UpKey(pBuf, pCnt, Send, Printf, bufEcho);
			*psizeEcho = 0U;
			return ASCII_CHAR;
		/* Down Key */
		case (DATA08)DIRECTION_DN:
			*pCnt -= 3U;
			UsrCmd_Process_DownKey(pBuf, pCnt, Send, Printf, bufEcho);
			*psizeEcho = 0U;
			return ASCII_CHAR;
		case (DATA08)DIRECTION_RT:
		case (DATA08)DIRECTION_LT:
			bufEcho[0] = 0x1BU;
			bufEcho[1] = 0x5BU;
			bufEcho[2] = pBuf[*pCnt - 1U];
			*pCnt -= 3U;
			*psizeEcho = 3U;
			return KEY_CODE;
		default:
			break;
	}
	return KEY_CODE;
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Process_UpKey
|  BRIEF         : UP directional key processing
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
PRIVATE void 
UsrCmd_Process_UpKey(DATA08 pBuf[], 
					CNT32 *pCnt, 
					void (*Send)(DATA08 data[], SIZE32 size), 
					void (*Printf)(const CHAR08 format[], ...), 
					DATA08 bufEcho [])
{
	/* If none of the commands are used?*/
	if(UsrInpCmd.nbrOfCurrCmd == 0U)
	{
		return;
	}

	/* Temporary saving of current input to buffer if Up Arrow key is pressed with current input present */
	if(UsrInpCmd.outCmd == UsrInpCmd.inpCmd)
	{
		if(*pCnt != 0U)
		{
			bufEcho[0] = 0U;
			pBuf[*pCnt] = bufEcho[0];
			(*pCnt)++;
			/* Copy the Rx input statement as it is to the user command buffer */
			Memory08_Copy(&UsrInpCmd.buf[UsrInpCmd.outCmd][0], &pBuf[0], *pCnt);
		}
	}
	
	if(UsrInpCmd.outCmd == 0U)
	{
		UsrInpCmd.outCmd = NbrOfUsrCmdBuf;
	}
	UsrInpCmd.outCmd--;

	if(UsrInpCmd.outCmd >= UsrInpCmd.nbrOfCurrCmd)
	{
		UsrInpCmd.outCmd++;
		if(UsrInpCmd.outCmd == NbrOfUsrCmdBuf)
		{
			UsrInpCmd.outCmd = 0U;
		}
		return;
	}

	if(UsrInpCmd.outCmd != UsrInpCmd.inpCmd)
	{
		Send_PrevCmdLine(Send, Printf);
		*pCnt = (CNT32)Memory08_Copy_TillZero(&pBuf[0], &UsrInpCmd.buf[UsrInpCmd.outCmd][0]);
	}
	else
	{
		UsrInpCmd.outCmd++;
		if(UsrInpCmd.outCmd == NbrOfUsrCmdBuf)
		{
			UsrInpCmd.outCmd = 0U;
		}
	}
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Process_DownKey
|  BRIEF         : DOWN direction key processing
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
PRIVATE void 
UsrCmd_Process_DownKey(DATA08 pBuf[], 
						CNT32 *pCnt, 
						void (*Send)(DATA08 data[], SIZE32 size), 
						void (*Printf)(const CHAR08 format[], ...), 
						DATA08 bufEcho[])
{			
	IDX32			idx;
	IDX32			idxSrc = 0U;
	IDX32			idxDst = 0U;

	/* ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½Ô·ï¿½ ï¿½ï¿½ï¿½ï¿½Æ®ï¿½ï¿½ ï¿½Ô·ï¿½ï¿½Îµï¿½ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½Îµï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ */
	if(UsrInpCmd.outCmd != UsrInpCmd.inpCmd)
	{
		UsrInpCmd.outCmd++;
		if(UsrInpCmd.outCmd == NbrOfUsrCmdBuf)
		{
			UsrInpCmd.outCmd = 0U;
		}
		Send_PrevCmdLine(Send, Printf);
		idx = 0U;
		idxSrc = 0U;
		idxDst = 0U;
		while(UsrInpCmd.buf[UsrInpCmd.outCmd][idx] != 0U)
		{
			pBuf[idxDst] = UsrInpCmd.buf[UsrInpCmd.outCmd][idxSrc];
			idxSrc++;
			idxDst++;
			idx++;						
		}
		*pCnt = idx;
		if(UsrInpCmd.outCmd == UsrInpCmd.inpCmd)
		{
			idx = 0U;
			while(UsrInpCmd.buf[UsrInpCmd.outCmd][idx] != 0U)
			{
				UsrInpCmd.buf[UsrInpCmd.outCmd][idx] = 0U;
			}
		}
	}
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_Process_LastChar
|  BRIEF         :
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
PRIVATE eUsrCmdType	
UsrCmd_Process_LastChar(DATA08 pBuf[], 
						CNT32 *pCnt, 
						void (*Send)(DATA08 data[], SIZE32 size), 
						void (*Printf)(const CHAR08 format[], ...), 
						DATA08 bufEcho[], 
						SIZE32 *psizeEcho)
{
	switch(pBuf[*pCnt - 1U])
	{
		case (DATA08)ASCII_ETX:
			return ASCII_CTRL;
		case (DATA08)ASCII_BS:
		case (DATA08)ASCII_DEL:
			(*pCnt)--;
			if(*pCnt > 0U)
			{
				(*pCnt)--;
				bufEcho[0] = (DATA08)ASCII_BS;
				bufEcho[1] = (DATA08)ASCII_SPACE;
				bufEcho[2] = (DATA08)ASCII_BS;
				*psizeEcho = 3U;
			}
			return ASCII_CTRL;
		case (DATA08)ASCII_ESC:
			*pCnt = 0U;
			bufEcho[0] = (DATA08)ASCII_CR;
			bufEcho[1] = (DATA08)ASCII_LF;
			*psizeEcho = 2U;
			Send(bufEcho, *psizeEcho);
			*psizeEcho = 0U;
			Printf("%s", szPrompt);
			if (dbg_save_flag == 0U) {
				dbg_save_flag = 1U;
				UserCmd_DBG_Flag_Save();
			}
			UserCmd_All_Clear();
			return ASCII_CTRL;
		case (DATA08)ASCII_CR:
			pBuf[*pCnt - 1U] = 0U;
			bufEcho[0] = (DATA08)ASCII_CR;
			bufEcho[1] = (DATA08)ASCII_LF;
			*psizeEcho = 2U;
			if (dbg_save_flag == 1U) {
				dbg_save_flag = 0U;
				UserCmd_DBG_Flag_Restore();
			}
			return UsrCOMMAND;
		default:
			bufEcho[0] = pBuf[*pCnt - 1U];
			*psizeEcho = 1U;
			return ASCII_CHAR;
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : task_monitor
|  BRIEF      : Remaining stack monitoring
|  PARAMETERS : task id
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void task_monitor(osThreadId_t tid)
{
	mprintf("Remaining stack space : %d\r\n", osThreadGetStackSpace(tid));
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_DBG
|  BRIEF         : Set whether to output debug logs
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_DBG(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	CHAR08		*szName = NULL, *szNext = NULL;
	
	szName = String_Assort_Word(szArg, &szNext);
	
	if (0)
	{
	}
	else if(strcmp(szName, "ERROR") == 0)
	{
		if ((dbg_flag & DBG_FLAG_DEBUG_ERR) == DBG_FLAG_DEBUG_ERR)
		{
			Printf("[ERROR] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_DEBUG_ERR);
		}
		else
		{
			Printf("[ERROR] debug print on\r\n");
			dbg_flag |= DBG_FLAG_DEBUG_ERR;
		}
	}	
	else if(strcmp(szName, "I2C") == 0)
	{
		if ((dbg_flag & DBG_FLAG_I2C_RX) == DBG_FLAG_I2C_RX)
		{
			Printf("[I2C_RX] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_I2C_RX);
		}
		else
		{
			Printf("[I2C_RX] debug print on\r\n");
			dbg_flag |= DBG_FLAG_I2C_RX;
		}
	}
	else if(strcmp(szName, "CAN") == 0)
	{
		if ((dbg_flag & DBG_FLAG_CAN) == DBG_FLAG_CAN)
		{
			Printf("[CAN] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_CAN);
		}
		else
		{
			Printf("[CAN] debug print on\r\n");
			dbg_flag |= DBG_FLAG_CAN;
		}
	}
	else if(strcmp(szName, "SPI") == 0)
	{
		if ((dbg_flag & DBG_FLAG_SPI) == DBG_FLAG_SPI)
		{
			Printf("[SPI] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_SPI);
		}
		else
		{
			Printf("[SPI] debug print on\r\n");
			dbg_flag |= DBG_FLAG_SPI;
		}
	}
	else if(strcmp(szName, "TCMS") == 0)
	{
		if ((dbg_flag & DBG_FLAG_TCMS) == DBG_FLAG_TCMS)
		{
			Printf("[TCMS] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_TCMS);
		}
		else
		{
			Printf("[TCMS] debug print on\r\n");
			dbg_flag |= DBG_FLAG_TCMS;
		}
	}
	else if(strcmp(szName, "DGNS") == 0)
	{
		if ((dbg_flag & DBG_FLAG_DGNS) == DBG_FLAG_DGNS)
		{
			Printf("[DGNS] debug print off\r\n");
			dbg_flag &= ~(DBG_FLAG_DGNS);
		}
		else
		{
			Printf("[DGNS] debug print on\r\n");
			dbg_flag |= DBG_FLAG_DGNS;
		}
	}

	else
	{
		Printf("DBG Commend Retry..\r\n");
	}

}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_DBG
|  BRIEF         : Set whether to output debug logs
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_COM(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	CHAR08		*szName = NULL, *szNext = NULL;
	szName = String_Assort_Word(szArg, &szNext);
	
	if (0)
	{
	}
	else if(strcmp(szName, "CANTX") == 0)
	{
		if ((com_flag & COM_FLAG_CAN_TX) == COM_FLAG_CAN_TX)
		{
			Printf("[CAN_TX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_CAN_TX);
		}
		else
		{
			Printf("[CAN_TX] debug print on\r\n");
			com_flag |= COM_FLAG_CAN_TX;
		}
	}
	else if(strcmp(szName, "CANRX") == 0)
	{
		if ((com_flag & COM_FLAG_CAN_RX) == COM_FLAG_CAN_RX)
		{
			Printf("[CAN_RX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_CAN_RX);
		}
		else
		{
			Printf("[CAN_RX] debug print on\r\n");
			com_flag |= COM_FLAG_CAN_RX;
		}
	}
	else if(strcmp(szName, "SPITX") == 0)
	{
		if ((com_flag & COM_FLAG_SPI_TX) == COM_FLAG_SPI_TX)
		{
			Printf("[SPI_TX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_SPI_TX);
		}
		else
		{
			Printf("[SPI_TX] debug print on\r\n");
			com_flag |= COM_FLAG_SPI_TX;
		}
	}
	else if(strcmp(szName, "SPIRX") == 0)
	{
		if ((com_flag & COM_FLAG_SPI_RX) == COM_FLAG_SPI_RX)
		{
			Printf("[SPI_RX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_SPI_RX);
		}
		else
		{
			Printf("[SPI_RX] debug print on\r\n");
			com_flag |= COM_FLAG_SPI_RX;
		}
	}
	else if(strcmp(szName, "TCMSTX") == 0)
	{
		if ((com_flag & COM_FLAG_TCMS_TX) == COM_FLAG_TCMS_TX)
		{
			Printf("[TCMS_TX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_TCMS_TX);
		}
		else
		{
			Printf("[TCMS_TX] debug print on\r\n");
			com_flag |= COM_FLAG_TCMS_TX;
		}
	}
	else if(strcmp(szName, "DGNSTX") == 0)
	{
		if ((com_flag & COM_FLAG_DGNS_TX) == COM_FLAG_DGNS_TX)
		{
			Printf("[DGNS_TX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_DGNS_TX);
		}
		else
		{
			Printf("[DGNS_TX] debug print on\r\n");
			com_flag |= COM_FLAG_DGNS_TX;
		}
	}

	else if(strcmp(szName, "TCMSRX") == 0)
	{
		if ((com_flag & COM_FLAG_TCMS_RX) == COM_FLAG_TCMS_RX)
		{
			Printf("[TCMS_RX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_TCMS_RX);
		}
		else
		{
			Printf("[TCMS_RX] debug print on\r\n");
			com_flag |= COM_FLAG_TCMS_RX;
		}
	}
	else if(strcmp(szName, "DGNSRX") == 0)
	{
		if ((com_flag & COM_FLAG_DGNS_RX) == COM_FLAG_DGNS_RX)
		{
			Printf("[DGNS_RX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_DGNS_RX);
		}
		else
		{
			Printf("[DGNS_RX] debug print on\r\n");
			com_flag |= COM_FLAG_DGNS_RX;
		}
	}
	else if(strcmp(szName, "485TX") == 0)
	{
		if ((com_flag & COM_FLAG_485_TX) == COM_FLAG_485_TX)
		{
			Printf("[485_TX] debug print off\r\n");
			com_flag &= ~(COM_FLAG_485_TX);
		}
		else
		{
			Printf("[485_TX] debug print on\r\n");
			com_flag |= COM_FLAG_485_TX;
		}
	}	
	else
	{
		Printf("COM Commend Retry..\r\n");
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_ACC
|  BRIEF         : Set whether to output debug logs
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_ACC(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	CHAR08		*szName = NULL, *szNext = NULL;
	szName = String_Assort_Word(szArg, &szNext);
	
	if (0)
	{
	}
	else if(strcmp(szName, "1") == 0)
	{
		Acc_cmd_set(Poll_Both_Axis);
	}
	else if(strcmp(szName, "2") == 0)
	{
		Acc_cmd_set(Poll_X);
	}
	else if(strcmp(szName, "3") == 0)
	{
		Acc_cmd_set(Poll_Y);
	}	
	else if(strcmp(szName, "4") == 0)
	{
		Acc_cmd_set(Averaging_ON);
	}
	else if(strcmp(szName, "5") == 0)
	{
		Acc_cmd_set(Reset);
	}
	else if(strcmp(szName, "6") == 0)
	{
		Acc_cmd_set(Update);
	}	
	else
	{
		Printf("ACC Commend Retry..\r\n");
	}
}

/*---------------------------------------------------------------------------
|  FUNCTIONS     : UsrCmd_ACC
|  BRIEF         : Set whether to output debug logs
|  PARAMETERS    : none
|  RETURNS       : none
+----------------------------------------------------------------------------*/
void UsrCmd_CAN_break_cnt_set(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	CHAR08		*szName = NULL, *szNext = NULL;
	szName = String_Assort_Word(szArg, &szNext);
	uint32_t value;

	value = (uint32_t)String_Cnvt_AscToInteger(szName);
	
	CAN_SendData_break_cnt_set(value);
}

void UsrCmd_TASK_MON(void (*Printf)(const CHAR08 format[], ...), ATOZ szArg)
{
	Printf("\r\n*********** Task Stack Size Information START ***********\r\n");
	
	Printf("[SPI_TX]Remaining stack space : %d\r\n"			, osThreadGetStackSpace(spi_txHandle));
	Printf("[SPI_RX]Remaining stack space : %d\r\n"			, osThreadGetStackSpace(spi_rxHandle));
	Printf("[CAN1_TX]Remaining stack space : %d\r\n"		, osThreadGetStackSpace(can1_txHandle));
	Printf("[CAN1_RX]Remaining stack space : %d\r\n"		, osThreadGetStackSpace(can1_rxHandle));
	Printf("[CAN2_RX]Remaining stack space : %d\r\n"		, osThreadGetStackSpace(can2_rxHandle));
	Printf("[DEC_CAN_TX]Remaining stack space : %d\r\n" 	, osThreadGetStackSpace(dec_can_txHandle));
	Printf("[TCMS_TX]Remaining stack space : %d\r\n"		, osThreadGetStackSpace(tcms_txHandle));
	Printf("[DGNS_TX]Remaining stack space : %d\r\n"		, osThreadGetStackSpace(dgns_txHandle));
	Printf("[ETH_RX]Remaining stack space : %d\r\n"			, osThreadGetStackSpace(ethernet_rxHandle));
	Printf("[RS_232]Remaining stack space : %d\r\n"			, osThreadGetStackSpace(rs232Handle));
	Printf("[I2C]Remaining stack space : %d\r\n"			, osThreadGetStackSpace(temper_rxHandle));
	Printf("[RS_485]Remaining stack space : %d\r\n"			, osThreadGetStackSpace(uart6Handle));

	Printf("\r\n*********** Task Stack Size Information END ***********\r\n");
}
/* ------------------------------- Private functions End ---------------------*/




