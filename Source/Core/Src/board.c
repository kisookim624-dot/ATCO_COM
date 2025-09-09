/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    board.c
  * @brief   This file provides functions for board status check.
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
#include "UsrCmdlnp.h"  
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "cmsis_os.h"
#include "cmsis_os2.h"

#include "main.h"
#include "board.h"
#include "gpio.h"
#include "usart.h"

/* Private defines -----------------------------------------------------------*/
#define	NORMAL		0
#define	FAULT		1
#define	ERR_CNT_MEX	5

#define TEMPERATURE_MAX (100)
#define TEMPERATURE_MIN (-30)
#define	USE_5V_FUALT	0

/* Public variables ----------------------------------------------------------*/
/* USER CODE BEGIN Variables */
Fault_status board_fault;

/* USER CODE END Variables */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
uint8_t Com_Id_Setting_Flag = 0;
uint8_t System_CLK_err_cnt;

/* USER CODE END Variables */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

/* Public application code ---------------------------------------------------*/
/* USER CODE BEGIN Application */
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Set_board_location
|  BRIEF      : Set board location
|  PARAMETERS : Location Information in CPU commuication 
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Set_board_location(uint8_t loc)
{
	loc &= 0x1F;
	
	switch(loc)
	{
	case 0x01:
	case 0x02:
		Com_Id_Setting_Flag = ATC1_COM_ID;	// ATC #1
		mprintf("\r\nBoard Location : ATC #1\r\n");
		break;
	case 0x04:
	case 0x08:
		Com_Id_Setting_Flag = ATC2_COM_ID;	// ATC #2
		mprintf("\r\nBoard Location : ATC #2\r\n");
		break;
	case 0x10:
		Com_Id_Setting_Flag = ATO_COM_ID;	// ATO
		mprintf("\r\nBoard Location : ATO\r\n");
		break;
	default	:
		Com_Id_Setting_Flag = NOT_COM_ID;	// Not Com ID
		mprintf("\r\nBoard Location : ID FAULT\r\n");
		break;
	}
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Get_board_location
|  BRIEF      : Get board location
|  PARAMETERS : None 
|  RETURNS    : Location Information
+----------------------------------------------------------------------------*/
uint8_t Get_board_location(void)
{
	return Com_Id_Setting_Flag;
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Check_FW_CRC
|  BRIEF      : Firmware Validation
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Check_FW_CRC(void)
{
	
	board_fault.bit.Firmware_CRC_Error = NORMAL;	// CRC OK
	board_fault.bit.Firmware_CRC_Error = FAULT;		// CRC Error

	if(board_fault.bit.Firmware_CRC_Error == NORMAL)
	{
		//mprintf("\r\n[Board Status] FW CRC OK\r\n");
	}
	else
	{
		PRINTF_ERROR("\r\n[Board Status] FW CRC Fault\r\n");
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Check_System_CLK
|				/ Clear_System_CLK_err_cnt
|  BRIEF      : Pulse check input to "CLK_MON_STATUS" pin
|				/ Clear System CLK error Counter
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Check_System_CLK(void)
{
	System_CLK_err_cnt++;

	if(System_CLK_err_cnt > ERR_CNT_MEX)
	{
		if(board_fault.bit.System_CLK_fault == NORMAL)
		{
			board_fault.bit.System_CLK_fault = FAULT;
			
			PRINTF_ERROR("\r\n[Board Status] System CLK Fault\r\n");
		}
	}
}

void Clear_System_CLK_err_cnt(void)
{
	System_CLK_err_cnt = 0;
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Check_Voltage
|  BRIEF      : Check the voltage status of the board
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Check_Voltage(void)
{
	eFLG cur_v3_ov_flag = False, cur_v3_uv_flag = False;
#if (USE_5V_FUALT)
	eFLG cur_v5_uv_flag = False;
#endif

	/* 3.3V Over Voltage Check */
	cur_v3_ov_flag = (eFLG)HAL_GPIO_ReadPin(PWR_3V3_FAULT_OVn_GPIO_Port, PWR_3V3_FAULT_OVn_Pin);
	if(cur_v3_ov_flag == False)
	{
		if(board_fault.bit.V3_fault == NORMAL)
		{
			board_fault.bit.V3_fault = FAULT;
			PRINTF_ERROR("\r\n[Board Status] 3.3V Power over Voltage Fault\r\n");
		}
	}

	/* 3.3V Under Voltage Check */
	cur_v3_uv_flag = (eFLG)HAL_GPIO_ReadPin(PWR_3V3_FAULT_UVn_GPIO_Port, PWR_3V3_FAULT_UVn_Pin);
	if(cur_v3_uv_flag == False)
	{
		if(board_fault.bit.V3_fault == NORMAL)
		{
			board_fault.bit.V3_fault = FAULT;
			PRINTF_ERROR("\r\n[Board Status] 3.3V Power under Voltage Fault\r\n");
		}
	}

#if (USE_5V_FUALT)
	/* 5V Under Voltage Check */
	cur_v5_uv_flag = (eFLG)HAL_GPIO_ReadPin(PWR_5V_FAULT_UVn_GPIO_Port, PWR_5V_FAULT_UVn_Pin);
	if(cur_v5_uv_flag == False)
	{
		if(board_fault.bit.V5_fault == NORMAL)
		{
			board_fault.bit.V5_fault = FAULT;
			PRINTF_ERROR("\r\n[Board Status] 5V Power under Voltage Fault\r\n");
		}
	}
#endif
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Check_board_status
|  BRIEF      : check the status of the board
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Check_board_status(void)
{
	if((board_fault.value & 0xFF7F) != 0)
	{
		board_fault.bit.Board_Status_abnormal = FAULT;
		PRINTF_ERROR("\r\n[Board Status] Fault Bit -> %04x\r\n", board_fault.value);
	}
	else
	{
		board_fault.bit.Board_Status_abnormal = NORMAL;
	}
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Check_temperature
|  BRIEF      : Check board temperature
|  PARAMETERS : temperature
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Check_temperature(int32_t temp)
{
	if((temp < TEMPERATURE_MAX) && (temp > TEMPERATURE_MIN))
	{
		board_fault.bit.High_temperature_fault = NORMAL;
		board_fault.bit.Low_temperature_fault = NORMAL;
	}
	else if((temp >= TEMPERATURE_MAX) || (board_fault.bit.High_temperature_fault == NORMAL))
	{
		board_fault.bit.High_temperature_fault = FAULT;
		PRINTF_ERROR("\r\n[Board Status] Board temperature Fault(High)\r\n");
	}
	else if((temp <= TEMPERATURE_MIN) || (board_fault.bit.Low_temperature_fault == NORMAL))
	{
		board_fault.bit.Low_temperature_fault = FAULT;
		PRINTF_ERROR("\r\n[Board Status] Board temperature Fault(Low)\r\n");
	}
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Check_RAM
|  BRIEF      : MCU RAM test results
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Check_RAM(void)
{
	
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Check_Register
|  BRIEF      : MCU Register test results
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Check_Register(void)
{
	
}

/* USER CODE END Application */

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
/*---------------------------------------------------------------------------
|  FUNCTIONS  : 
|  BRIEF      : 
|  PARAMETERS : 
|  RETURNS    : 
+----------------------------------------------------------------------------*/

/* USER CODE END Application */

