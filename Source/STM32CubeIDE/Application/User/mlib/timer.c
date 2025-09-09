/*
 * timer.c
 *
 *  Created on: 2022. 12. 19.
 *      Author: user
 */
#include "main.h"
#include "timer.h"
#include "gpio.h"


#define TIMx                           TIM3
#define TIMx_CLK_ENABLE()              __HAL_RCC_TIM3_CLK_ENABLE()
/* Definition for TIMx's NVIC */
#define TIMx_IRQn                      TIM3_IRQn
#define TIMx_IRQHandler                TIM3_IRQHandler

/* TIM handle declaration */
static TIM_HandleTypeDef    TimHandle;
/* Prescaler declaration */
uint32_t uwPrescalerValue = 0u;

void TIMx_IRQHandler(void);


void TIMx_IRQHandler(void)
{
  	HAL_TIM_IRQHandler(&TimHandle);
}


/**
  * @brief TIM MSP Initialization
  *        This function configures the hardware resources used in this example:
  *           - Peripheral's clock enable
  * @param htim: TIM handle pointer
  * @retval None
  */
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim)
{
  /*##-1- Enable peripheral clock #################################*/
  /* TIMx Peripheral clock enable */
  TIMx_CLK_ENABLE();
  
  /*##-2- Configure the NVIC for TIMx ########################################*/
  /* Set the TIMx priority */
  HAL_NVIC_SetPriority(TIMx_IRQn, (uint32_t)IRQ_Priority_SystemTIM, 0); // jhkang_20190823

  /* Enable the TIMx global Interrupt */
  HAL_NVIC_EnableIRQ(TIMx_IRQn);
}


int32_t Internal_TimerInitialize(void)
{
	HAL_TIM_Base_MspInit(&TimHandle);

   	/* Compute the prescaler value to have TIMx counter clock equal to 10000 Hz */
  	uwPrescalerValue = (uint32_t)((SystemCoreClock / 2U) / 10000U) - 1U;

	/* Set TIMx instance */
	TimHandle.Instance = TIMx; // TIM3
	/* Initialize TIMx peripheral as follows:
		 + Period = 10000 - 1
		 + Prescaler = ((SystemCoreClock / 2)/10000) - 1
		 + ClockDivision = 0
		 + Counter direction = Up
	*/
	TimHandle.Init.Period			 = 10u - 1u;     /* 1ms */
	TimHandle.Init.Prescaler		 = uwPrescalerValue;
	TimHandle.Init.ClockDivision	 = 0u;
	TimHandle.Init.CounterMode		 = TIM_COUNTERMODE_UP;
	TimHandle.Init.RepetitionCounter = 0u;
	TimHandle.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	
	if (HAL_TIM_Base_Init(&TimHandle) != HAL_OK)
	{
	   /* Initialization Error */
	   // Error_Handler();
	}
	
	/*##-2- Start the TIM Base generation in interrupt mode ####################*/
	/* Start Channel1 */
	if (HAL_TIM_Base_Start_IT(&TimHandle) != HAL_OK)
	{
	  /* Starting Error */
	  //Error_Handler();
		  ;
		  
	}
	return 1;
}


