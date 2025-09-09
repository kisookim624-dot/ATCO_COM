/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    board.h
  * @brief   This file contains all the function prototypes for
  *          the board.c file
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
#ifndef __BOARD_H__
#define __BOARD_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

/* USER CODE BEGIN Public defines */
/* ATC_ATO_COM_ID */
#define NOT_COM_ID		0
#define ATC1_COM_ID		1
#define ATC2_COM_ID		2
#define ATO_COM_ID		3

/* USER CODE END Public defines */

/* USER CODE BEGIN Public typedef */
/* Board Fault status */
typedef struct
{
	uint16_t V3_fault:1;
	uint16_t V5_fault:1;
	uint16_t spare4:1;
	uint16_t spare3:1;
	uint16_t spare2:1;
	uint16_t spare1:1;
	uint16_t System_CLK_fault:1;
	uint16_t Firmware_CRC_Error:1;
	uint16_t MCU_Register_test:1;
	uint16_t RAM_test:1;
	uint16_t spare7:1;
	uint16_t spare6:1;
	uint16_t High_temperature_fault:1;
	uint16_t Low_temperature_fault:1;
	uint16_t spare5:1;
	uint16_t Board_Status_abnormal:1;
}Fault_status_bit;

typedef union
{
	Fault_status_bit bit;
	uint16_t value;
}Fault_status;

/* USER CODE END Public typedef */

/* USER CODE BEGIN Public Variables */
extern uint8_t Com_Id_Setting_Flag;	/* COM_ID Setting -> Not Used : 0x00, ATC#1 : 0x01 or 0x02, ATC#2 : 0x04 or 0x08, ATO : 0x10  */
extern Fault_status board_fault;

/* USER CODE END Public Variables */

/* USER CODE BEGIN Public Prototypes */
extern void Set_board_location(uint8_t loc);
extern uint8_t Get_board_location(void);
extern void Check_FW_CRC(void);
extern void Check_System_CLK(void);
extern void Clear_System_CLK_err_cnt(void);
extern void Check_Voltage(void);
extern void Check_board_status(void);
extern void Check_temperature(int32_t temp);

/* USER CODE END Public Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __BOARD_H__ */
