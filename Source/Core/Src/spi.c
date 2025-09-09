/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    spi.c
  * @brief   This file provides code for the configuration
  *          of the SPI instances.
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
/* Includes ------------------------------------------------------------------*/
#include "spi.h"

/* USER CODE BEGIN 0 */
#include "cmsis_os2.h"
#include "rbuff.h"
#include "usart.h"
#include "board.h"

#define USE_NSS_SOFT_CONTROL 0

SPI_TX_Packet bSPI1;
SPI_RX_Packet bSPI2;
SPI_RX_Packet bSPI4;
SPI_TX_Packet bSPI5;

#if (SPI_RX_PROC_CHANGE)
SPI_RX_Packet bSPI2[SPI_DMA_BUF_MAX];
SPI_RX_Packet bSPI4[SPI_DMA_BUF_MAX];

SPI_DMA_BUF bdma_spi2;
SPI_DMA_BUF bdma_spi4;
#endif

rbuf_t s2_rbuffer;
rbuf_t s4_rbuffer;
/* USER CODE END 0 */

SPI_HandleTypeDef hspi1;
SPI_HandleTypeDef hspi2;
SPI_HandleTypeDef hspi4;
SPI_HandleTypeDef hspi5;
DMA_HandleTypeDef hdma_spi1_tx;
DMA_HandleTypeDef hdma_spi2_rx;
DMA_HandleTypeDef hdma_spi4_rx;
DMA_HandleTypeDef hdma_spi5_tx;

uint8_t spi2_abort;
uint8_t spi4_abort;

/* SPI1 init function */
void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  //hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.NSS = SPI_NSS_HARD_OUTPUT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 7;
  hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  //hspi1.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  hspi1.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */
  /*
	if(HAL_SPI_Transmit_DMA(&hspi1, (uint8_t*)master_buffer_tx, MASTER_TX_SIZE) != HAL_OK)
	{
	  // Error Handler
	}
	*/
  /* USER CODE END SPI1_Init 2 */

}
/* SPI2 init function */
void MX_SPI2_Init(void)
{

  /* USER CODE BEGIN SPI2_Init 0 */
  rbuf_init(&s2_rbuffer);
  /* USER CODE END SPI2_Init 0 */

  /* USER CODE BEGIN SPI2_Init 1 */

  /* USER CODE END SPI2_Init 1 */
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_SLAVE;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES_RXONLY;
  hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi2.Init.NSS = SPI_NSS_HARD_INPUT;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 7;
  hspi2.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi2.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI2_Init 2 */
  if(HAL_SPI_Receive_DMA(&hspi2, bSPI2.data, SPI_DATA_SIZE) != HAL_OK)
  {
    // Error Handler
  }
  /* USER CODE END SPI2_Init 2 */

}
/* SPI4 init function */
void MX_SPI4_Init(void)
{

  /* USER CODE BEGIN SPI4_Init 0 */
  rbuf_init(&s4_rbuffer);
  /* USER CODE END SPI4_Init 0 */

  /* USER CODE BEGIN SPI4_Init 1 */

  /* USER CODE END SPI4_Init 1 */
  hspi4.Instance = SPI4;
  hspi4.Init.Mode = SPI_MODE_SLAVE;
  hspi4.Init.Direction = SPI_DIRECTION_2LINES_RXONLY;
  hspi4.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi4.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi4.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi4.Init.NSS = SPI_NSS_HARD_INPUT;
  hspi4.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi4.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi4.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi4.Init.CRCPolynomial = 7;
  hspi4.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi4.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
  if (HAL_SPI_Init(&hspi4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI4_Init 2 */
  if(HAL_SPI_Receive_DMA(&hspi4, bSPI4.data, SPI_DATA_SIZE) != HAL_OK)
  {
    // Error Handler
  }
  /* USER CODE END SPI4_Init 2 */

}
/* SPI5 init function */
void MX_SPI5_Init(void)
{

  /* USER CODE BEGIN SPI5_Init 0 */

  /* USER CODE END SPI5_Init 0 */

  /* USER CODE BEGIN SPI5_Init 1 */

  /* USER CODE END SPI5_Init 1 */
  hspi5.Instance = SPI5;
  hspi5.Init.Mode = SPI_MODE_MASTER;
  hspi5.Init.Direction = SPI_DIRECTION_2LINES;
  hspi5.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi5.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi5.Init.CLKPhase = SPI_PHASE_1EDGE;
  //hspi5.Init.NSS = SPI_NSS_SOFT;
  hspi5.Init.NSS = SPI_NSS_HARD_OUTPUT;
  hspi5.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
  hspi5.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi5.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi5.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi5.Init.CRCPolynomial = 7;
  hspi5.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  //hspi5.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  hspi5.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
  if (HAL_SPI_Init(&hspi5) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI5_Init 2 */

  /* USER CODE END SPI5_Init 2 */

}

void HAL_SPI_MspInit(SPI_HandleTypeDef* spiHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(spiHandle->Instance==SPI1)
  {
  /* USER CODE BEGIN SPI1_MspInit 0 */

  /* USER CODE END SPI1_MspInit 0 */
    /* SPI1 clock enable */
    __HAL_RCC_SPI1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**SPI1 GPIO Configuration
    PA5     ------> SPI1_SCK
    PB5     ------> SPI1_MOSI
    */
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF5_SPI1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF5_SPI1;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* SPI1 DMA Init */
    /* SPI1_TX Init */
    hdma_spi1_tx.Instance = DMA2_Stream3;
    hdma_spi1_tx.Init.Channel = DMA_CHANNEL_3;
    hdma_spi1_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_spi1_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_spi1_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_spi1_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_spi1_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_spi1_tx.Init.Mode = DMA_NORMAL;
    hdma_spi1_tx.Init.Priority = DMA_PRIORITY_LOW;
    hdma_spi1_tx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_spi1_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(spiHandle,hdmatx,hdma_spi1_tx);

    /* SPI1 interrupt Init */
    HAL_NVIC_SetPriority(SPI1_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(SPI1_IRQn);
  /* USER CODE BEGIN SPI1_MspInit 1 */
#if !(USE_NSS_SOFT_CONTROL)
	SPI1_NSS_Enable;
#endif
  /* USER CODE END SPI1_MspInit 1 */
  }
  else if(spiHandle->Instance==SPI2)
  {
  /* USER CODE BEGIN SPI2_MspInit 0 */
    __HAL_RCC_GPIOI_CLK_ENABLE();

    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);

    HAL_NVIC_SetPriority(EXTI0_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);
  /* USER CODE END SPI2_MspInit 0 */
    /* SPI2 clock enable */
    __HAL_RCC_SPI2_CLK_ENABLE();

    __HAL_RCC_GPIOI_CLK_ENABLE();
    /**SPI2 GPIO Configuration
    PI0     ------> SPI2_NSS
    PI1     ------> SPI2_SCK
    PI3     ------> SPI2_MOSI
    */
    GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF5_SPI2;
    HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);

    /* SPI2 DMA Init */
    /* SPI2_RX Init */
    hdma_spi2_rx.Instance = DMA1_Stream3;
    hdma_spi2_rx.Init.Channel = DMA_CHANNEL_0;
    hdma_spi2_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_spi2_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_spi2_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_spi2_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_spi2_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_spi2_rx.Init.Mode = DMA_NORMAL;
    hdma_spi2_rx.Init.Priority = DMA_PRIORITY_LOW;
    hdma_spi2_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_spi2_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(spiHandle,hdmarx,hdma_spi2_rx);

    /* SPI2 interrupt Init */
    HAL_NVIC_SetPriority(SPI2_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(SPI2_IRQn);
  /* USER CODE BEGIN SPI2_MspInit 1 */

  /* USER CODE END SPI2_MspInit 1 */
  }
  else if(spiHandle->Instance==SPI4)
  {
  /* USER CODE BEGIN SPI4_MspInit 0 */
    __HAL_RCC_GPIOE_CLK_ENABLE();

	GPIO_InitStruct.Pin = GPIO_PIN_4;
    GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

	HAL_NVIC_SetPriority(EXTI4_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(EXTI4_IRQn);
  /* USER CODE END SPI4_MspInit 0 */
    /* SPI4 clock enable */
    __HAL_RCC_SPI4_CLK_ENABLE();

    __HAL_RCC_GPIOE_CLK_ENABLE();
    /**SPI4 GPIO Configuration
    PE2     ------> SPI4_SCK
    PE4     ------> SPI4_NSS
    PE6     ------> SPI4_MOSI
    */
    GPIO_InitStruct.Pin = GPIO_PIN_2|GPIO_PIN_4|GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF5_SPI4;
    HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

    /* SPI4 DMA Init */
    /* SPI4_RX Init */
    hdma_spi4_rx.Instance = DMA2_Stream0;
    hdma_spi4_rx.Init.Channel = DMA_CHANNEL_4;
    hdma_spi4_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_spi4_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_spi4_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_spi4_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_spi4_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_spi4_rx.Init.Mode = DMA_NORMAL;
    hdma_spi4_rx.Init.Priority = DMA_PRIORITY_LOW;
    hdma_spi4_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_spi4_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(spiHandle,hdmarx,hdma_spi4_rx);

    /* SPI4 interrupt Init */
    HAL_NVIC_SetPriority(SPI4_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(SPI4_IRQn);
  /* USER CODE BEGIN SPI4_MspInit 1 */

  /* USER CODE END SPI4_MspInit 1 */
  }
  else if(spiHandle->Instance==SPI5)
  {
  /* USER CODE BEGIN SPI5_MspInit 0 */

  /* USER CODE END SPI5_MspInit 0 */
    /* SPI5 clock enable */
    __HAL_RCC_SPI5_CLK_ENABLE();

    __HAL_RCC_GPIOF_CLK_ENABLE();
    __HAL_RCC_GPIOH_CLK_ENABLE();
    /**SPI5 GPIO Configuration
    PF11     ------> SPI5_MOSI
    PH6     ------> SPI5_SCK
    */
    GPIO_InitStruct.Pin = GPIO_PIN_11;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF5_SPI5;
    HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF5_SPI5;
    HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);

    /* SPI5 DMA Init */
    /* SPI5_TX Init */
    hdma_spi5_tx.Instance = DMA2_Stream4;
    hdma_spi5_tx.Init.Channel = DMA_CHANNEL_2;
    hdma_spi5_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_spi5_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_spi5_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_spi5_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_spi5_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_spi5_tx.Init.Mode = DMA_NORMAL;
    hdma_spi5_tx.Init.Priority = DMA_PRIORITY_LOW;
    hdma_spi5_tx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_spi5_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(spiHandle,hdmatx,hdma_spi5_tx);

    /* SPI5 interrupt Init */
    HAL_NVIC_SetPriority(SPI5_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(SPI5_IRQn);
  /* USER CODE BEGIN SPI5_MspInit 1 */
#if !(USE_NSS_SOFT_CONTROL)
	SPI5_NSS_Enable;
#endif
  /* USER CODE END SPI5_MspInit 1 */
  }
}

void HAL_SPI_MspDeInit(SPI_HandleTypeDef* spiHandle)
{

  if(spiHandle->Instance==SPI1)
  {
  /* USER CODE BEGIN SPI1_MspDeInit 0 */

  /* USER CODE END SPI1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_SPI1_CLK_DISABLE();

    /**SPI1 GPIO Configuration
    PA5     ------> SPI1_SCK
    PB5     ------> SPI1_MOSI
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_5);

    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_5);

    /* SPI1 DMA DeInit */
    HAL_DMA_DeInit(spiHandle->hdmatx);

    /* SPI1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(SPI1_IRQn);
  /* USER CODE BEGIN SPI1_MspDeInit 1 */

  /* USER CODE END SPI1_MspDeInit 1 */
  }
  else if(spiHandle->Instance==SPI2)
  {
  /* USER CODE BEGIN SPI2_MspDeInit 0 */

  /* USER CODE END SPI2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_SPI2_CLK_DISABLE();

    /**SPI2 GPIO Configuration
    PI0     ------> SPI2_NSS
    PI1     ------> SPI2_SCK
    PI3     ------> SPI2_MOSI
    */
    HAL_GPIO_DeInit(GPIOI, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_3);

    /* SPI2 DMA DeInit */
    HAL_DMA_DeInit(spiHandle->hdmarx);

    /* SPI2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(SPI2_IRQn);
  /* USER CODE BEGIN SPI2_MspDeInit 1 */

  /* USER CODE END SPI2_MspDeInit 1 */
  }
  else if(spiHandle->Instance==SPI4)
  {
  /* USER CODE BEGIN SPI4_MspDeInit 0 */

  /* USER CODE END SPI4_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_SPI4_CLK_DISABLE();

    /**SPI4 GPIO Configuration
    PE2     ------> SPI4_SCK
    PE4     ------> SPI4_NSS
    PE6     ------> SPI4_MOSI
    */
    HAL_GPIO_DeInit(GPIOE, GPIO_PIN_2|GPIO_PIN_4|GPIO_PIN_6);

    /* SPI4 DMA DeInit */
    HAL_DMA_DeInit(spiHandle->hdmarx);

    /* SPI4 interrupt Deinit */
    HAL_NVIC_DisableIRQ(SPI4_IRQn);
  /* USER CODE BEGIN SPI4_MspDeInit 1 */

  /* USER CODE END SPI4_MspDeInit 1 */
  }
  else if(spiHandle->Instance==SPI5)
  {
  /* USER CODE BEGIN SPI5_MspDeInit 0 */

  /* USER CODE END SPI5_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_SPI5_CLK_DISABLE();

    /**SPI5 GPIO Configuration
    PF11     ------> SPI5_MOSI
    PH6     ------> SPI5_SCK
    */
    HAL_GPIO_DeInit(GPIOF, GPIO_PIN_11);

    HAL_GPIO_DeInit(GPIOH, GPIO_PIN_6);

    /* SPI5 DMA DeInit */
    HAL_DMA_DeInit(spiHandle->hdmatx);

    /* SPI5 interrupt Deinit */
    HAL_NVIC_DisableIRQ(SPI5_IRQn);
  /* USER CODE BEGIN SPI5_MspDeInit 1 */

  /* USER CODE END SPI5_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
	if (hspi->Instance == SPI1)
	{
#if (USE_NSS_SOFT_CONTROL)
		SPI1_NSS_Disable;
#endif
		HAL_GPIO_TogglePin(SPI1_TX_LED_GPIO_Port, SPI1_TX_LED_Pin);
	}
	if (hspi->Instance == SPI5)
	{
#if (USE_NSS_SOFT_CONTROL)
		SPI5_NSS_Disable;
#endif
		HAL_GPIO_TogglePin(SPI2_TX_LED_GPIO_Port, SPI2_TX_LED_Pin);
	}
}

#if 0
void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
	if (hspi->Instance == SPI2)
	{
		//HAL_SPI_DMAStop(hspi);
		rbuf_put(&s2_rbuffer, bSPI2.data, SPI_DATA_SIZE);
		osEventFlagsSet(spi_rx_evtHandle, SPI2_RX_EVT);
		
		HAL_GPIO_TogglePin(SPI2_RX_LED_GPIO_Port, SPI2_RX_LED_Pin);
	
		if(HAL_SPI_Receive_DMA(&hspi2, bSPI2.data, SPI_DATA_SIZE) != HAL_OK)
		{
			// Error Handler
		}
		else 
		{
			//rbuf_put(&s4_rbuffer, slave_buffer_rx, 8);
		}
	}
	if (hspi->Instance == SPI4)
	{
		//HAL_SPI_DMAStop(hspi);
		rbuf_put(&s4_rbuffer, bSPI4.data, SPI_DATA_SIZE);
		osEventFlagsSet(spi_rx_evtHandle, SPI1_RX_EVT);
		
		HAL_GPIO_TogglePin(SPI1_RX_LED_GPIO_Port, SPI1_RX_LED_Pin);
	
		if(HAL_SPI_Receive_DMA(&hspi4, bSPI4.data, SPI_DATA_SIZE) != HAL_OK)
		{
			// Error Handler
		} 
		else 
		{
			//rbuf_put(&s4_rbuffer, slave_buffer_rx, 8);
		}
	}
}
#endif

/**
  * @brief  SPI Abort Complete callback.
  * @param  hspi SPI handle.
  * @retval None
  */
void HAL_SPI_AbortCpltCallback(SPI_HandleTypeDef *hspi)
{
  if (hspi->Instance == SPI2)
  {
    if(bSPI2.header.len != 0)
    {
	    rbuf_put(&s2_rbuffer, bSPI2.data, (bSPI2.header.len + 2U)); //SPI_DATA_SIZE -> bSPI2.header.len
	    //rbuf_put(&s2_rbuffer, bSPI2.data, SPI_DATA_SIZE);
	    osEventFlagsSet(spi_rx_evtHandle, SPI2_RX_EVT);
	    HAL_GPIO_TogglePin(SPI2_RX_LED_GPIO_Port, SPI2_RX_LED_Pin);
    }

    memset(bSPI2.data, 0, 512);
    if(HAL_SPI_Receive_DMA(&hspi2, bSPI2.data, SPI_DATA_SIZE) != HAL_OK)
    {
      // Error Handler
      spi2_abort = 0;
      HAL_GPIO_WritePin(DEBUGLED2_GPIO_Port, DEBUGLED2_Pin, GPIO_PIN_RESET);
    }
    else 
    {
      //rbuf_put(&s4_rbuffer, slave_buffer_rx, 8);
    }
  }
  if (hspi->Instance == SPI4)
  {
    if(bSPI4.header.len != 0)
    {
	    rbuf_put(&s4_rbuffer, bSPI4.data, (bSPI4.header.len + 2U));
	    //rbuf_put(&s4_rbuffer, bSPI4.data, SPI_DATA_SIZE);
	    osEventFlagsSet(spi_rx_evtHandle, SPI1_RX_EVT);
	    HAL_GPIO_TogglePin(SPI1_RX_LED_GPIO_Port, SPI1_RX_LED_Pin);
    }

	memset(bSPI4.data, 0, 512);
   	if(HAL_SPI_Receive_DMA(&hspi4, bSPI4.data, SPI_DATA_SIZE) != HAL_OK)
    {
      	// Error Handler
      	spi4_abort = 0;
      	HAL_GPIO_WritePin(DEBUGLED1_GPIO_Port, DEBUGLED1_Pin, GPIO_PIN_RESET);
    }
    else 
    {
    	//rbuf_put(&s4_rbuffer, slave_buffer_rx, 8);
    }
  }
}

#if (SPI_RX_PROC_CHANGE)
void SPI_ReceiveCplt(SPI_HandleTypeDef *hspi)
{
	SPI_DMA_BUF *bdma;

	if(hspi->Instance == SPI2)
	{
		bdma = *bdma_spi2;
	}
	else if(hspi->Instance == SPI4)
	{
		bdma = *bdma_spi4;
	}

	if(HAL_SPI_Receive_DMA(hspi, bdma.pkt[bdma.head].data, SPI_DATA_SIZE) != HAL_OK)
    {
      	// Error Handler
    }

	rbuf_put(&s2_rbuffer, bdma.pkt[bdma.tail].data, (bdma.pkt[bdma.tail].header.len + 2U));
	memset((uint8_t*)bdma.pkt[bdma.tail], 0, sizeof(SPI_RX_Packet));
	bdma.tail = bdma.head;
	bdma.head = (bdma.head + 1) % SPI_DMA_BUF_MAX;

	osEventFlagsSet(spi_rx_evtHandle, SPI2_RX_EVT);
    HAL_GPIO_TogglePin(SPI2_RX_LED_GPIO_Port, SPI2_RX_LED_Pin);	
}
#endif

void ForceInterval(uint8_t num, uint32_t tick)
{
	uint32_t curr_tick = HAL_GetTick();
	static uint32_t prev_tick[2U] = {0U, };

	if(num < 2U)
	{
		if((curr_tick - prev_tick[num]) < tick)	// 5ms
		{
			// A���?B�� TX ���۽� ���� ���͹� ����
			while(1U)
			{
				osDelay(1); // 1ms
				curr_tick = HAL_GetTick();
				if((curr_tick - prev_tick[num]) >= tick)
				{
					break;
				}
			}
		}

		prev_tick[num] = curr_tick;
	}
}

void spi_tx(SPI_HandleTypeDef *hspix, uint8_t *spi_p, uint16_t len)
{
	HAL_StatusTypeDef status;
	
	if(hspix->Instance == SPI1)
	{
		if(Com_Id_Setting_Flag == ATO_COM_ID)
		{
			ForceInterval(0U, 5U);
		}
		
#if (USE_NSS_SOFT_CONTROL)
		while(SPI1_NSS_STATUS == SPI_NSS_Enable)
		{
			uint8_t cnt;

			cnt++;
			if(cnt < 5)	
			{
				mprintf("SPI1 %d\r\n",cnt);
				osDelay(1);
			}
			else
			{
				mprintf("[SPI TX Task] SPI1 nss not reset\r\n");
				break;
			}
		}
#endif
		memcpy(&bSPI1, spi_p, len);
#if (USE_NSS_SOFT_CONTROL)
		SPI1_NSS_Enable;
#endif
		
		
		status = HAL_SPI_Transmit_DMA(hspix, bSPI1.data, len);
		if(status != HAL_OK)
		{
		  //error
		  mprintf("[SPI TX Task] SPI1 DMA Tx State:%d\n", hspix->hdmatx->State);
		  HAL_DMA_Abort(hspix->hdmatx);
		  mprintf("[SPI TX Task] SPI1 DMA TX Fail, status : %d -> DMA Abort (%d)\r\n", status, hspix->ErrorCode);
		}

		while (HAL_SPI_GetState(hspix) != HAL_SPI_STATE_READY);
	}
	else if(hspix->Instance == SPI5)
	{
		if(Com_Id_Setting_Flag == ATO_COM_ID)
		{
			ForceInterval(1U, 5U);
		}
		
#if (USE_NSS_SOFT_CONTROL)
		while(SPI5_NSS_STATUS == SPI_NSS_Enable)
		{
			uint8_t cnt;

			cnt++;
			if(cnt < 5)	
			{
				mprintf("SPI5 %d\r\n",cnt);
				osDelay(1);
			}
			else
			{
				mprintf("[SPI TX Task] SPI5 nss not reset\r\n");
				break;
			}
		}
#endif
		memcpy(&bSPI5, spi_p, len);
#if (USE_NSS_SOFT_CONTROL)
		SPI5_NSS_Enable;
#endif
		
		
		status = HAL_SPI_Transmit_DMA(hspix, bSPI5.data, len);
		if(status != HAL_OK)
		{
		  //error
		  mprintf("[SPI TX Task] SPI5 DMA Tx State:%d\n", hspix->hdmatx->State);
		  HAL_DMA_Abort(hspix->hdmatx);
		  mprintf("[SPI TX Task] SPI5 DMA TX Fail, status : %d -> DMA Abort (%d)\r\n", status, hspix->ErrorCode);
		}

		while (HAL_SPI_GetState(hspix) != HAL_SPI_STATE_READY);
	}
	osDelay(1);
}
/* USER CODE END 1 */
