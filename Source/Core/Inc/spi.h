/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    spi.h
  * @brief   This file contains all the function prototypes for
  *          the spi.c file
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
#ifndef __SPI_H__
#define __SPI_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
#include "main.h"
#include "cmsis_os2.h"
#include "rbuff.h"
/* USER CODE END Includes */

extern SPI_HandleTypeDef hspi1;

extern SPI_HandleTypeDef hspi2;

extern SPI_HandleTypeDef hspi4;

extern SPI_HandleTypeDef hspi5;

/* USER CODE BEGIN Private defines */
#define SPI_DATA_SIZE 512
#define SPI_DMA_BUF_MAX 8

#define SPI1_RX_EVT 0x0001
#define SPI2_RX_EVT 0x0002

#define SPI_TX_EVT_CAN_MSG		0x0001
#define SPI_TX_EVT_TCMS_MSG		0x0002
#define SPI_TX_EVT_DGNS_MSG		0x0004
#define SPI_TX_EVT_EVENT_LOG	0x0008
#define SPI_TX_EVT_ALWAY_LOG	0x0010
#if (ACC_ADD)
#define SPI_TX_EVT_ACC_MSG		0x0020
#endif

#define SPI_NSS_Enable		GPIO_PIN_RESET
#define SPI_NSS_Disable		GPIO_PIN_SET
#define SPI1_NSS_Enable		HAL_GPIO_WritePin(GPIOA, (uint16_t)GPIO_PIN_4, GPIO_PIN_RESET)
#define SPI1_NSS_Disable	HAL_GPIO_WritePin(GPIOA, (uint16_t)GPIO_PIN_4, GPIO_PIN_SET)
#define SPI1_NSS_STATUS		HAL_GPIO_ReadPin(GPIOA, (uint16_t)GPIO_PIN_4)
#define SPI5_NSS_Enable		HAL_GPIO_WritePin(GPIOH, (uint16_t)GPIO_PIN_5, GPIO_PIN_RESET)
#define SPI5_NSS_Disable	HAL_GPIO_WritePin(GPIOH, (uint16_t)GPIO_PIN_5, GPIO_PIN_SET)
#define SPI5_NSS_STATUS		HAL_GPIO_ReadPin(GPIOH, (uint16_t)GPIO_PIN_5)

/* SPI receive communication interface header */
typedef struct
{
	uint16_t	len;
	uint8_t		seq;
	uint8_t		dst;
	uint8_t		type;
	uint8_t		loc;
}SPI_RX_Header;

/* SPI receive communication Interface */
typedef union
{
	SPI_RX_Header	header;
	uint8_t			data[SPI_DATA_SIZE];
}SPI_RX_Packet;

/* SPI transmit communication interface header */
typedef struct
{
	uint16_t	size;
	uint8_t		seq;
	uint8_t		type;
}SPI_TX_Header;

/* SPI transmit communication interface trailer */
typedef struct
{
	uint8_t		spare[2];
	uint16_t	status;
	uint8_t		ver;
	uint8_t		build_year;
	uint8_t		build_mon;
	uint8_t		build_day;
}SPI_TX_Trailer;

/* SPI transmit communication interface */
typedef union
{
	SPI_TX_Header	header;
	uint8_t			data[SPI_DATA_SIZE];
}SPI_TX_Packet;

/* SPI rx dma */
typedef struct
{
	uint8_t head;
	uint8_t tail;
	SPI_RX_Packet pkt[SPI_DMA_BUF_MAX];
}SPI_DMA_BUF;

extern SPI_HandleTypeDef hspi1;
extern SPI_HandleTypeDef hspi2;
extern SPI_HandleTypeDef hspi4;
extern SPI_HandleTypeDef hspi5;
extern rbuf_t s2_rbuffer;
extern rbuf_t s4_rbuffer;

extern osEventFlagsId_t spi_rx_evtHandle;
extern osEventFlagsId_t spi_tx_evtHandle;
extern osMutexId_t Spi_MutexHandle;
/* USER CODE END Private defines */

void MX_SPI1_Init(void);
void MX_SPI2_Init(void);
void MX_SPI4_Init(void);
void MX_SPI5_Init(void);

/* USER CODE BEGIN Prototypes */
void spi_tx(SPI_HandleTypeDef *hspix, uint8_t *spi_p, uint16_t len);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __SPI_H__ */

