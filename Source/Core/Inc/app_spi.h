/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    spi.h
  * @brief   This file contains all the function prototypes for
  *          the app_spi.c file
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
#ifndef __APP_SPI_H__
#define __APP_SPI_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

/* USER CODE BEGIN Public defines */
#define EVENT_CHECK(X,Y)	((X & Y) == Y)
/* USER CODE END Public defines */
/* DEBUG */
#define SPI_TX_TEST			0U
#define TASK_STACK_MON		0U
/* DEBUG END */

//#if (TASK_STACK_MON)
extern osThreadId_t spi_txHandle;
extern osThreadId_t spi_rxHandle;
//#endif

/* USER CODE BEGIN Public typedef */
/* USER CODE END Public typedef */

/* USER CODE BEGIN Public Variables */
/* USER CODE END Public Variables */

/* USER CODE BEGIN Prototypes */
extern void spi_tx_proc(void);
extern void spi_rx_proc(void);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __APP_SPI_H__ */
