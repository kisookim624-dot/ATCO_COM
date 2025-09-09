/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f7xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "CSIN_TYPE.h"

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define SPI2_RX_LED_Pin GPIO_PIN_8
#define SPI2_RX_LED_GPIO_Port GPIOI
#define SPI1_RX_LED_Pin GPIO_PIN_13
#define SPI1_RX_LED_GPIO_Port GPIOC
#define RS485_TX4_LED_Pin GPIO_PIN_14
#define RS485_TX4_LED_GPIO_Port GPIOC
#define RS485_RX4_LED_Pin GPIO_PIN_15
#define RS485_RX4_LED_GPIO_Port GPIOC
#define RS485_TX3_LED_Pin GPIO_PIN_10
#define RS485_TX3_LED_GPIO_Port GPIOI
#define MASTER_ID_Pin GPIO_PIN_11
#define MASTER_ID_GPIO_Port GPIOI
#define RS485_RX3_LED_Pin GPIO_PIN_8
#define RS485_RX3_LED_GPIO_Port GPIOF
#define SPI2_TX_LED_Pin GPIO_PIN_9
#define SPI2_TX_LED_GPIO_Port GPIOF
#define USART2_DIR_Pin GPIO_PIN_0
#define USART2_DIR_GPIO_Port GPIOC
#define UART4_DIR_Pin GPIO_PIN_1
#define UART4_DIR_GPIO_Port GPIOC
#define DEBUGLED1_Pin GPIO_PIN_2
#define DEBUGLED1_GPIO_Port GPIOH
#define CPU_RUN_LED_Pin GPIO_PIN_4
#define CPU_RUN_LED_GPIO_Port GPIOH
#define SPI5_NSS_SOFT_Pin GPIO_PIN_5
#define SPI5_NSS_SOFT_GPIO_Port GPIOH
#define SPI1_NSS_SOFT_Pin GPIO_PIN_4
#define SPI1_NSS_SOFT_GPIO_Port GPIOA
#define PWR_3V3_FAULT_UVn_Pin GPIO_PIN_7
#define PWR_3V3_FAULT_UVn_GPIO_Port GPIOA
#define WDI_Pin GPIO_PIN_0
#define WDI_GPIO_Port GPIOB
#define Board_ID1_Pin GPIO_PIN_2
#define Board_ID1_GPIO_Port GPIOB
#define DEBUGLED2_Pin GPIO_PIN_10
#define DEBUGLED2_GPIO_Port GPIOH
#define CAN2_RX_LED_Pin GPIO_PIN_13
#define CAN2_RX_LED_GPIO_Port GPIOB
#define CAN2_TX_LED_Pin GPIO_PIN_14
#define CAN2_TX_LED_GPIO_Port GPIOB
#define FMC_A20_GPIO_Pin GPIO_PIN_15
#define FMC_A20_GPIO_GPIO_Port GPIOB
#define CAN1_RX_LED_Pin GPIO_PIN_6
#define CAN1_RX_LED_GPIO_Port GPIOG
#define USART3_DIR_Pin GPIO_PIN_7
#define USART3_DIR_GPIO_Port GPIOG
#define USART6_DIR_Pin GPIO_PIN_8
#define USART6_DIR_GPIO_Port GPIOG
#define PWR_3V3_FAULT_OVn_Pin GPIO_PIN_8
#define PWR_3V3_FAULT_OVn_GPIO_Port GPIOA
#define SPI1_TX_LED_Pin GPIO_PIN_11
#define SPI1_TX_LED_GPIO_Port GPIOA
#define Board_ID0_Pin GPIO_PIN_12
#define Board_ID0_GPIO_Port GPIOA
#define PWR_5V_FAULT_UVn_Pin GPIO_PIN_6
#define PWR_5V_FAULT_UVn_GPIO_Port GPIOD
#define LED_OEN_Pin GPIO_PIN_15
#define LED_OEN_GPIO_Port GPIOG
#define CAN1_TX_LED_Pin GPIO_PIN_7
#define CAN1_TX_LED_GPIO_Port GPIOB
#define RS485_TX1_LED_Pin GPIO_PIN_4
#define RS485_TX1_LED_GPIO_Port GPIOI
#define RS485_RX1_LED_Pin GPIO_PIN_5
#define RS485_RX1_LED_GPIO_Port GPIOI
#define RS485_TX2_LED_Pin GPIO_PIN_6
#define RS485_TX2_LED_GPIO_Port GPIOI
#define RS485_RX2_LED_Pin GPIO_PIN_7
#define RS485_RX2_LED_GPIO_Port GPIOI
/* USER CODE BEGIN Private defines */

/* Com Data Type Defines */
#define CPU1_to_CPU2		0U
#define CPU2_to_CPU1		1U
#define ATC_to_ATO			2U
#define ATO_to_ATC			3U
#define TCMS_SDR			4U
#define TCMS_SD				5U
#define CPU_to_TEST			6U
#define TEST_to_CPU			7U
#define Event_Log			8U
#define Always_Log			9U
#define Event_Log_Save_Ack	10U
#define Always_Log_Save_Ack	11U
#define DEC_to_ATO			12U
#define ATO_to_DEC			13U
#define	CPUA_to_CPUB		14U
#define CPUB_to_CPUA		15U
#define SET_LOC				16U
#define Data_Type_MAX		17U

#define Accelerometer		20U

#define ACC_ADD	1
#if (ACC_ADD)
#define Accelerometer		20U
#endif
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
