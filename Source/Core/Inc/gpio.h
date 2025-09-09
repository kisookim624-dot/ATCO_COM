/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.h
  * @brief   This file contains all the function prototypes for
  *          the gpio.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2022 STMicroelectronics.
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
#ifndef __GPIO_H__
#define __GPIO_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */
/*typedef enum eGpioIoNum_tag
{
	DV_LED_OEN,
	DEV_WDI,
	DV_CAN_TX1_LED,
	DV_CAN_RX1_LED,
	DV_CAN_TX2_LED,
	DV_CAN_RX2_LED,
	DV_SPI_TX1_LED,
	DV_SPI_RX1_LED,
	DV_SPI_TX2_LED,
	DV_SPI_RX2_LED,
	DV_485_TX1_LED,
	DV_485_RX1_LED,
	DV_485_TX2_LED,
	DV_485_RX2_LED,
	DV_485_TX3_LED,
	DV_485_RX3_LED,
	DV_485_TX4_LED,
	DV_485_RX4_LED,
	UART2_DIR,
	UART3_DIR,
	UART4_DIR,
	USART6_DIR,
	DV_CPU_RUN_LED,	
	DEV_MASTER_ID,
	DEV_BOARD_ID_0,
	DEV_BOARD_ID_1,
	DEV_PWR5V_UNDER,
	DEV_PWR3V_OVER,
	DEV_PWR3V_UNDER,
	DEV_DEBUGLED1,
	DEV_DEBUGLED2,
	DEV_IO_GPIO_NBR
} eGpioIoNum;

typedef struct SetGpioInfo_tag
{
	eGpioIoNum		IoName;
	GPIO_TypeDef	*pIoPort;
	GPIO_InitTypeDef Io_Info;
	GPIO_PinState IoOutV;
}SetGpioInfo;

extern const SetGpioInfo GpioIOSet[DEV_IO_GPIO_NBR];*/ // delete

/* USER CODE END Private defines */

void MX_GPIO_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */

