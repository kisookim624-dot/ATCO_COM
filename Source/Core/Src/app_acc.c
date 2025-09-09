/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_acc.c
  * @brief   This file provides functions for accelerometer application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "cmsis_os.h"
#include "cmsis_os2.h"

#include "rbuff.h"
#include "msg.h"
#include "board.h"

#include "main.h"
#include "app_acc.h"
#include "usart.h"
#include "crc.h"
/* Private defines -----------------------------------------------------------*/

/* Public variables ----------------------------------------------------------*/
/* USER CODE BEGIN Variables */
extern rbuf_t acc_data;
/* USER CODE END Variables */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
const Acc_Cmd cmd_set[Cmd_Max] = 
{
	{Poll_Both_Axis	, {0xA9, 0x73, 0xE2, 0x00, 0x00, 0x00, 0x00}, 3},
	{Poll_X			, {0xA9, 0x71, 0xE4, 0x00, 0x00, 0x00, 0x00}, 3},
	{Poll_Y			, {0xA9, 0x72, 0xE3, 0x00, 0x00, 0x00, 0x00}, 3},
	{Averaging_ON	, {0xAC, 0x73, 0xC5, 0x1A, 0x00, 0x00, 0x00}, 4},
	{Reset			, {0xAC, 0x73, 0x03, 0xDC, 0x00, 0x00, 0x00}, 4},	
	{Update			, {0xAC, 0x73, 0x00, 0xDF, 0x00, 0x00, 0x00}, 4},
};

eAcc_Cmd_Num cmd_num;
Acc_Cmd acc_buf;

/* USER CODE END Variables */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
#if (ACC_ADD)
uint8_t ACC_Packet_Verify(uint8_t *buf);
#endif
/* USER CODE END FunctionPrototypes */

/* Public application code ---------------------------------------------------*/
/* USER CODE BEGIN Application */

/*---------------------------------------------------------------------------
|  FUNCTIONS  : 
|  BRIEF      : 
|  PARAMETERS : 
|  RETURNS    : 
+----------------------------------------------------------------------------*/
void Acc_proc(void)
{
	uint32_t evt;
	uint8_t buf[7];
#if (ACC_ADD)
	uint8_t msg[4];
	uint8_t can_msg[21] = {0, };
	uint32_t crc;

	acc_buf = cmd_set[Poll_X];
#endif

	/* Infinite loop */
	for(;;)
	{
		evt = osEventFlagsWait(uart6_evtHandle, 0x000FU, osFlagsWaitAny, osWaitForever);
		if(EVENT_CHECK(evt, ACC_TX_EVT))
		{
			USendData(&huart6, acc_buf.cmd, acc_buf.cmd_size);
#if !(ACC_ADD)
			HEXA_View_new((uint8_t *)"[ACC TX]", acc_buf.cmd, acc_buf.cmd_size, 8);
#endif
		}
		if(EVENT_CHECK(evt, ACC_RX_EVT))
		{
			while(rbuf_isin(&acc_data))
			{
				rbuf_get(&acc_data, &buf, 7);
#if (ACC_ADD)
				if(ACC_Packet_Verify(buf))
				{
					msg[0] = 0x00;
					msg[1] = buf[2];
					msg[2] = buf[3];
					msg[3] = buf[4];
					
					//Acc_To_Spi_Msg_Put(msg);

					if(Com_Id_Setting_Flag == ATC1_COM_ID)
					{
						memcpy(&can_msg[5], msg, 4U);
						can_msg[0] = 19U;
						can_msg[4] = Accelerometer;

						crc = Csin_update_crc(crc32_init_val_csin, can_msg, 17U);
						memcpy(can_msg[9], (uint8_t*)&crc, 4U);

						Spi_To_Can_MSG_Put(can_msg);
					}
				}
#endif
			}
		}
	}
}

#if (ACC_ADD)
/*---------------------------------------------------------------------------
|  FUNCTIONS  : ACC_Packet_Verify
|  BRIEF      : prefix, checksum check
|  PARAMETERS : received packet buffer
|  RETURNS    : result (0:Fail, 1:OK)
+----------------------------------------------------------------------------*/
uint8_t ACC_Packet_Verify(uint8_t *buf)
{
	uint8_t prefix = buf[ACC_PKT_LOC_PREFIX];
	uint8_t pkt_size, checksum, checksum_loc;
	uint8_t i;
	uint16_t sum = 0U;

	/* Prefix Check */
	switch(prefix)
	{
	#if 0	// not used
	case ACC_RX_PREFIX_VARIABLE:
		// 
		break;
	case ACC_RX_PREFIX_4BYTE:
		pkt_size = 4U;
		checksum_loc = 3U;
		break;
	#endif
	case ACC_RX_PREFIX_7BYTE:
		pkt_size = 7U;
		checksum_loc = 6U;
		break;
	default:
		mprintf("[ACC RX] prefix err (%d)\n", prefix);
		return 0;
	}

	/* Checksum Check */
	/*for(i = 0;i < checksum_loc;i++)
	{
		sum += (uint16_t)buf[i];
	}
	checksum = ~((uint8_t)(sum & 0x0F) + (uint8_t)((sum & 0xF0) >> 8U));
	
	if(checksum != buf[checksum_loc])
	{
		mprintf("[ACC RX] checksum err (%X)\n", checksum);
		HEXA_View_new((uint8_t *)"[ACC RX Task]", buf, 7U, 8);
		return 0;
	}*/

	return 1;
}
#endif	// ACC_ADD

/*---------------------------------------------------------------------------
|  FUNCTIONS  : 
|  BRIEF      : 
|  PARAMETERS : 
|  RETURNS    : 
+----------------------------------------------------------------------------*/
void Acc_cmd_set(eAcc_Cmd_Num cmd_num)
{
	acc_buf = cmd_set[cmd_num];
	osEventFlagsSet(uart6_evtHandle, ACC_TX_EVT);
}

/* USER CODE END Application */

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
/* USER CODE END Application */

