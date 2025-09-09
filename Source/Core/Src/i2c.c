/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    i2c.c
  * @brief   This file provides code for the configuration
  *          of the I2C instances.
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
#include "usart.h"
#include "cmsis_os.h"
#include "UsrCmdlnp.h"
#include "board.h"
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "i2c.h"

/* USER CODE BEGIN 0 */
void tmp100_init();
/* USER CODE END 0 */

I2C_HandleTypeDef hi2c4;

/* I2C4 init function */
void MX_I2C4_Init(void)
{

  /* USER CODE BEGIN I2C4_Init 0 */

  /* USER CODE END I2C4_Init 0 */

  /* USER CODE BEGIN I2C4_Init 1 */

  /* USER CODE END I2C4_Init 1 */
  hi2c4.Instance = I2C4;
  hi2c4.Init.Timing = 0x00909DED;
  hi2c4.Init.OwnAddress1 = 0;
  hi2c4.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c4.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c4.Init.OwnAddress2 = 0;
  hi2c4.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c4.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c4.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c4) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c4, I2C_ANALOGFILTER_DISABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c4, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C4_Init 2 */
  //tmp100_init();
  /* USER CODE END I2C4_Init 2 */

}

void HAL_I2C_MspInit(I2C_HandleTypeDef* i2cHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};
  if(i2cHandle->Instance==I2C4)
  {
  /* USER CODE BEGIN I2C4_MspInit 0 */

  /* USER CODE END I2C4_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_I2C4;
    PeriphClkInitStruct.I2c4ClockSelection = RCC_I2C4CLKSOURCE_PCLK1;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_RCC_GPIOH_CLK_ENABLE();
    /**I2C4 GPIO Configuration
    PH11     ------> I2C4_SCL
    PH12     ------> I2C4_SDA
    */
    GPIO_InitStruct.Pin = GPIO_PIN_11|GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF4_I2C4;
    HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);

    /* I2C4 clock enable */
    __HAL_RCC_I2C4_CLK_ENABLE();
  /* USER CODE BEGIN I2C4_MspInit 1 */

  /* USER CODE END I2C4_MspInit 1 */
  }
}

void HAL_I2C_MspDeInit(I2C_HandleTypeDef* i2cHandle)
{

  if(i2cHandle->Instance==I2C4)
  {
  /* USER CODE BEGIN I2C4_MspDeInit 0 */

  /* USER CODE END I2C4_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_I2C4_CLK_DISABLE();

    /**I2C4 GPIO Configuration
    PH11     ------> I2C4_SCL
    PH12     ------> I2C4_SDA
    */
    HAL_GPIO_DeInit(GPIOH, GPIO_PIN_11);

    HAL_GPIO_DeInit(GPIOH, GPIO_PIN_12);

  /* USER CODE BEGIN I2C4_MspDeInit 1 */

  /* USER CODE END I2C4_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
#define TMP100_SADDR	(0x48<<1)
enum I2C4_Mode
{
   TM_Init,
   TM_Recv
};

//uint8_t I2C_Mode;
uint8_t I2C4_Buffer[8] = {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};


void tmp100_init(void)
{
	I2C4_Buffer[0] = 0x01U;
	I2C4_Buffer[1] = 0x56U;
	//i2c_tx_size = 2;
	if(HAL_I2C_Master_Transmit(&hi2c4, (uint16_t)TMP100_SADDR, (uint8_t*)I2C4_Buffer, 2, 3000) != HAL_OK)
	{
		 mprintf("I2C Temperature tx err(0)\r\n");
	} 
	else
	{
		osDelay(10U);

		I2C4_Buffer[0] = 0x00U;

		if(HAL_I2C_Master_Transmit(&hi2c4, (uint16_t)TMP100_SADDR, (uint8_t*)I2C4_Buffer, 1, 3000) != HAL_OK)
		{
			mprintf("I2C Temperature tx err(1)\r\n");
		}
		else
		{
			mprintf("I2C Temperature Sensor Init Completed\r\n");
		}
	}
}

void temp_proc(void)
{
  int32_t tempH, tempL;
  tmp100_init();
  for(;;)
  {
		memset(I2C4_Buffer, 0x00, 8);
		osDelay(30U);

		if(HAL_I2C_Master_Receive(&hi2c4, (uint16_t)TMP100_SADDR, (uint8_t*)I2C4_Buffer, 2, 3000) != HAL_OK)
		{
			PRINTF_ERROR("I2C Temperature rx err\r\n");
		} 
		else
		{
			tempH = ((int32_t)(uint8_t)((I2C4_Buffer[0] & 0x40U) >> 6)*64)
				+ ((int32_t)((uint8_t)(((uint8_t)I2C4_Buffer[0] & 0x20U) >> 5))*32)
				+ ((int32_t)((uint8_t)(((uint8_t)I2C4_Buffer[0] & 0x10U) >> 4))*16)
				+ ((int32_t)((uint8_t)(((uint8_t)I2C4_Buffer[0] & 0x08U) >> 3))*8)
				+ ((int32_t)((uint8_t)(((uint8_t)I2C4_Buffer[0] & 0x04U) >> 2))*4)
				+ ((int32_t)((uint8_t)(((uint8_t)I2C4_Buffer[0] & 0x02U) >> 1))*2)
				+ ((int32_t)(uint8_t)(I2C4_Buffer[0] & 0x01U));

			tempL = ((int32_t)((uint8_t)((I2C4_Buffer[1] & 0x80U) >> 7))*5000)
				+ ((int32_t)((uint8_t)((I2C4_Buffer[1] & 0x40U) >> 6))*2500)
				+ ((int32_t)((uint8_t)((I2C4_Buffer[1] & 0x20U) >> 5))*1250)
				+ ((int32_t)((uint8_t)((I2C4_Buffer[1] & 0x10U) >> 4))*625);

			if((I2C4_Buffer[0] & 0x80U) == 0x80U)
			{
				tempH = tempH - 128;
				tempL = 10000 - tempL;

				if(tempL != 10000) { tempH = tempH + 1; }
			}
			
			PRINTF_I2C_RX("Temp [%d.%d]\r\n",tempH, tempL);
			Check_temperature(tempH);
		}
		osDelay(400);
	}
}

/* USER CODE END 1 */
