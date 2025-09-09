/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_acc.h
  * @brief   This file contains all the function prototypes for
  *          the app_acc.c file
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
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __APP_ACC_H__
#define __APP_ACC_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

/* USER CODE BEGIN Public defines */
#define EVENT_CHECK(X,Y)	((X & Y) == Y)

#define ACC_TX_EVT	0x0001
#define ACC_RX_EVT	0x0002

#if (ACC_ADD)
#define ACC_PKT_LOC_PREFIX	0U
#define ACC_PKT_LOC_UAID	1U
#define ACC_PKT_LOC_CONTENT	2U

#define ACC_RX_PREFIX_VARIABLE	0xA0	// Variable Length
#define ACC_RX_PREFIX_4BYTE		0xA3	// 4 Byte Response
#define ACC_RX_PREFIX_7BYTE		0xA6	// 7 Byte Response / Measurement Output Packet
#define ACC_TX_PREFIX_SHORT		0xA9	// Short Command / Poll / 3 Byte Command
#define ACC_TX_PREFIX_LONG		0xAC	// Long Command / 4 Byte Command
#define ACC_TX_PREFIX_EXTENDED	0xAF	// Extended Command / 5 Byte Command

#define ACC_UAID_X_AXIS			0x71
#endif

#define ACC_CMD_SIZE_MAX	7
/* USER CODE END Public defines */

/* USER CODE BEGIN Public typedef */
typedef enum
{
	Poll_Both_Axis,
	Poll_X,
	Poll_Y,
	Averaging_ON,
	Reset,
	Update,
	Cmd_Max
}eAcc_Cmd_Num;

typedef struct
{
	eAcc_Cmd_Num	cmd_name;
	uint8_t			cmd[ACC_CMD_SIZE_MAX];
	uint8_t			cmd_size;
}Acc_Cmd;
/* USER CODE END Public typedef */

/* USER CODE BEGIN Public Variables */
extern osEventFlagsId_t uart6_evtHandle;
/* USER CODE END Public Variables */

/* USER CODE BEGIN Prototypes */
void Acc_proc(void);
void Acc_cmd_set(eAcc_Cmd_Num cmd_num);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __APP_ACC_H__ */

