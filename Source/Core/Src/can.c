/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    can.c
  * @brief   This file provides code for the configuration
  *          of the CAN instances.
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
#include "can.h"

/* USER CODE BEGIN 0 */
/* Includes ------------------------------------------------------------------*/
#include "cmsis_os.h"
#include "cmsis_os2.h"
#include "app_spi.h"
#include "crc.h"
#include "gpio.h"
#include "msg.h"
#include "board.h"
#include "ethernet.h"
#include "UsrCmdlnp.h"
#include "MemLib.h"
/* Includes end ------------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
CAN_FilterTypeDef  sFilterConfig1;
CAN_FilterTypeDef  sFilterConfig2;
CAN_TxHeaderTypeDef   TxHeader;
CAN_TxHeaderTypeDef   TxHeader2;
CAN_RxHeaderTypeDef   RxHeader1;
CAN_RxHeaderTypeDef   RxHeader2;
/* CAN_TX Mailbox Declaration */
uint32_t              TxMailBox1;
uint32_t              TxMailBox2;

/* CAN_TX Buffer Declaration */
typeCAN_ATC1_2		ATC_COM_1_2_TxBuf;		/* CAN_TX ATC_TO_ATC_Type */
typeCAN_ATC_TO_ATO	ATC_To_ATO_TxBuf;		/* CAN_TX ATO_TO_ATC_Type */
typeCAN_ATC_TO_TEST	ATC_To_TEST_TxBuf;		/* CAN_TX ATC_TO_TEST_Type */
typeCAN_ATO_TO_ATC	ATO_To_ATC_TxBuf;		/* CAN_TX ATO_TO_ATC_Type */
typeCAN_DEC_TO_ATO	DEC_To_ATO_TxBuf;		/* CAN_TX DEC_TO_ATO Type */
typeCAN_ATO_TO_DEC	ATO_To_DEC_TxBuf;		/* CAN_TX DEC_TO_ATO Type */
typeCAN_ACC			ACC_To_ATO_TxBuf;		/* CAN_TX ACC_ATO Type */

void *atc_to_atc_send_soc;
void *atc_to_ato_send_soc;
void *atc_to_test_send_soc;
void *ato_to_atc_send_soc;
void *ato_to_dec_send_soc;
void *acc_to_ato_send_soc;
/* CAN_TX Buffer Declaration End */

static uint8_t Can1_Startflag = 0U;	/* CAN_TX Start Flag */
static uint8_t Dec_To_Atc_Startflag = 0U;	/* DEC -> ATO_COM CAN_CH2 RX Complete ? Ok : ATO_COM -> ATC_COM#1,#2 CAN_TX Start Flag */

/* CAN_RX Buffer Declaration */
static CAN_RX_BUFFER CAN1_Rx_Buffer;	/* CAN1 Ring_Buffer  -> CAN Frame ???? ?? ?????? ???? ????.*/
static CAN_RX_BUFFER CAN2_Rx_Buffer;	/* CAN2 Ring_Buffer  -> CAN Frame ???? ?? ?????? ???? ????.*/
CAN_RX_BUFFER atc1_to_atc2_data  = {0,};
CAN_RX_BUFFER atc2_to_atc1_data  = {0,};
CAN_RX_BUFFER atc1_to_ato_data   = {0,};
CAN_RX_BUFFER atc2_to_ato_data   = {0,};
CAN_RX_BUFFER ato_to_atc_data    = {0,};
CAN_RX_BUFFER dec_to_ato_data    = {0,};
#if 1	// 240618
CAN_RX_BUFFER test_to_cpu_data    = {0,};
#endif
CAN_RX_BUFFER acc_to_cpu_data    = {0,};

uint8_t	 com_rx_buffer[256];
uint8_t	 dec_com_tx_buffer[DEC_TO_ATO_SIZE] = {0,};
/* CAN_TX Buffer Declaration End*/

uint8_t can1_rx_in_flag = 0U;
uint8_t can_rx_packet_size = 0U;

uint32_t break_cnt_max = 100U;


uint32_t can_id[4][Data_Type_MAX] = {
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0x400, 0, 0x400, 0, 0, 0, 0x430, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0x410, 0x400, 0, 0, 0, 0x440, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0x100, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100, 0, 0, 0},
	};
uint32_t com1_can_id[Data_Type_MAX] = {
	0x400, 0, 0x400, 0, 0, 0, 0x430, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	};
uint32_t com2_can_id[Data_Type_MAX] = {
	0, 0x410, 0x400, 0, 0, 0, 0x440, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	};
uint32_t mem_can_id[Data_Type_MAX] = {
	0, 0, 0, 0x100, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x100, 0, 0, 0
	};
uint32_t *can_id_table;

/* Private variables end ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/
uint8_t SendData (CAN_HandleTypeDef *hcanx, uint8_t *buf, uint16_t sid, uint8_t can_ch);
uint32_t Can_Id_Setting_Proc(uint8_t id_setting);
uint8_t CAN_Rx_Buf_Proc(uint8_t can_select, uint32_t can_id);
uint8_t CAN_Rx_Select(uint8_t *can_data, uint32_t can_id);
uint8_t CAN_Rx_Ato_Select(uint8_t *can_data, uint32_t can_id);
uint8_t CAN_PktVerify(uint8_t *verify_data, uint8_t can_select);

void CAN_Send_Proc(uint8_t *can_data);
void CAN_DecData_Send_Proc(uint8_t *dec_data);
void ATC_TO_ATC_Setting_Proc(uint8_t *com_setting);
void ATC_TO_ATO_Setting_Proc(uint8_t *com_setting);
void ATC_TO_TEST_Setting_Proc(uint8_t *com_setting);
void ATO_TO_ATC_Setting_Proc(uint8_t *com_setting);
void ACC_TO_ATO_Setting_Proc(uint8_t *com_setting);

void Transmit_ATC_COM1_2_Update(uint8_t *update_setting);
void Transmit_ATC_TO_ATO_Update(uint8_t *update_setting);
void Transmit_ATC_TO_TEST_Update(uint8_t *update_setting);
void Transmit_ATO_TO_ATC_Update(uint8_t *update_setting);
void Transmit_ATO_TO_DEC_Update(uint8_t *update_setting);
void Transmit_ACC_TO_ATO_Update(uint8_t *update_setting);
void CAN_Pkt_Save(uint8_t can_select, uint32_t can_id);
void Can_Tx_Debug_Proc(uint8_t type);
void CAN_ReInit(CAN_HandleTypeDef *hcan);
/* Private function prototypes end -----------------------------------------------*/

/* USER CODE END 0 */

CAN_HandleTypeDef hcan1;
CAN_HandleTypeDef hcan2;

/* CAN1 init function */
void MX_CAN1_Init(void)
{

  /* USER CODE BEGIN CAN1_Init 0 */

  /* USER CODE END CAN1_Init 0 */

  /* USER CODE BEGIN CAN1_Init 1 */

  /* USER CODE END CAN1_Init 1 */
  hcan1.Instance = CAN1;
  hcan1.Init.Prescaler = 4;
  hcan1.Init.Mode = CAN_MODE_NORMAL;
  hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan1.Init.TimeSeg1 = CAN_BS1_8TQ;
  hcan1.Init.TimeSeg2 = CAN_BS2_1TQ;
  hcan1.Init.TimeTriggeredMode = DISABLE;
  hcan1.Init.AutoBusOff = DISABLE;
  hcan1.Init.AutoWakeUp = DISABLE;
  hcan1.Init.AutoRetransmission = ENABLE;
  hcan1.Init.ReceiveFifoLocked = DISABLE;
  hcan1.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN1_Init 2 */

  /* USER CODE END CAN1_Init 2 */

}
/* CAN2 init function */
void MX_CAN2_Init(void)
{

  /* USER CODE BEGIN CAN2_Init 0 */

  /* USER CODE END CAN2_Init 0 */

  /* USER CODE BEGIN CAN2_Init 1 */

  /* USER CODE END CAN2_Init 1 */
  hcan2.Instance = CAN2;
  hcan2.Init.Prescaler = 4;
  hcan2.Init.Mode = CAN_MODE_NORMAL;
  hcan2.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan2.Init.TimeSeg1 = CAN_BS1_8TQ;
  hcan2.Init.TimeSeg2 = CAN_BS2_1TQ;
  hcan2.Init.TimeTriggeredMode = DISABLE;
  hcan2.Init.AutoBusOff = DISABLE;
  hcan2.Init.AutoWakeUp = DISABLE;
  hcan2.Init.AutoRetransmission = ENABLE;
  hcan2.Init.ReceiveFifoLocked = DISABLE;
  hcan2.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN2_Init 2 */

  /* USER CODE END CAN2_Init 2 */

}

static uint32_t HAL_RCC_CAN1_CLK_ENABLED=0;

void HAL_CAN_MspInit(CAN_HandleTypeDef* canHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspInit 0 */

  /* USER CODE END CAN1_MspInit 0 */
    /* CAN1 clock enable */
    HAL_RCC_CAN1_CLK_ENABLED++;
    if(HAL_RCC_CAN1_CLK_ENABLED==1){
      __HAL_RCC_CAN1_CLK_ENABLE();
    }

    __HAL_RCC_GPIOI_CLK_ENABLE();
    __HAL_RCC_GPIOH_CLK_ENABLE();
    /**CAN1 GPIO Configuration
    PI9     ------> CAN1_RX
    PH13     ------> CAN1_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;
    HAL_GPIO_Init(GPIOI, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;
    HAL_GPIO_Init(GPIOH, &GPIO_InitStruct);

    /* CAN1_RX0_IRQn interrupt configuration */
    HAL_NVIC_SetPriority(CAN1_RX0_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(CAN1_RX0_IRQn);

  /* USER CODE BEGIN CAN1_MspInit 1 */

  /* USER CODE END CAN1_MspInit 1 */
  }
  else if(canHandle->Instance==CAN2)
  {
  /* USER CODE BEGIN CAN2_MspInit 0 */

  /* USER CODE END CAN2_MspInit 0 */
    /* CAN2 clock enable */
    __HAL_RCC_CAN2_CLK_ENABLE();
    HAL_RCC_CAN1_CLK_ENABLED++;
    if(HAL_RCC_CAN1_CLK_ENABLED==1){
      __HAL_RCC_CAN1_CLK_ENABLE();
    }

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**CAN2 GPIO Configuration
    PB12     ------> CAN2_RX
    PB6     ------> CAN2_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_6;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_CAN2;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* CAN2 interrupt Init */
    HAL_NVIC_SetPriority(CAN2_RX0_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(CAN2_RX0_IRQn);
  /* USER CODE BEGIN CAN2_MspInit 1 */

  /* USER CODE END CAN2_MspInit 1 */
  }
}

void HAL_CAN_MspDeInit(CAN_HandleTypeDef* canHandle)
{

  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspDeInit 0 */

  /* USER CODE END CAN1_MspDeInit 0 */
    /* Peripheral clock disable */
    HAL_RCC_CAN1_CLK_ENABLED--;
    if(HAL_RCC_CAN1_CLK_ENABLED==0){
      __HAL_RCC_CAN1_CLK_DISABLE();
    }

    /**CAN1 GPIO Configuration
    PI9     ------> CAN1_RX
    PH13     ------> CAN1_TX
    */
    HAL_GPIO_DeInit(GPIOI, GPIO_PIN_9);

    HAL_GPIO_DeInit(GPIOH, GPIO_PIN_13);

    /* CAN1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(CAN1_RX0_IRQn);
    //test
  /* USER CODE BEGIN CAN1_MspDeInit 1 */

  /* USER CODE END CAN1_MspDeInit 1 */
  }
  else if(canHandle->Instance==CAN2)
  {
  /* USER CODE BEGIN CAN2_MspDeInit 0 */

  /* USER CODE END CAN2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_CAN2_CLK_DISABLE();
    HAL_RCC_CAN1_CLK_ENABLED--;
    if(HAL_RCC_CAN1_CLK_ENABLED==0){
      __HAL_RCC_CAN1_CLK_DISABLE();
    }

    /**CAN2 GPIO Configuration
    PB12     ------> CAN2_RX
    PB6     ------> CAN2_TX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_12|GPIO_PIN_6);

    /* CAN2 interrupt Deinit */
    HAL_NVIC_DisableIRQ(CAN2_RX0_IRQn);
  /* USER CODE BEGIN CAN2_MspDeInit 1 */

  /* USER CODE END CAN2_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
void CanBus_RxInit(void)
{

	/* CAN_CH1 Filter */
	sFilterConfig1.FilterBank = 0;
	sFilterConfig1.FilterMode = CAN_FILTERMODE_IDMASK;
	sFilterConfig1.FilterScale = CAN_FILTERSCALE_16BIT;
	sFilterConfig1.FilterIdHigh = 0x0000;
	sFilterConfig1.FilterIdLow = 0x0000;
	sFilterConfig1.FilterMaskIdHigh = 0x0000;
	sFilterConfig1.FilterMaskIdLow = 0x0000;
	sFilterConfig1.FilterFIFOAssignment = CAN_RX_FIFO0;
	sFilterConfig1.FilterActivation = ENABLE;
	sFilterConfig1.SlaveStartFilterBank = 0; //14;

	if (HAL_CAN_ConfigFilter(&hcan1, &sFilterConfig1) != HAL_OK)
	{
		/* Filter configuration Error */
		Error_Handler();
	}

	/* Can Start */
	if (HAL_CAN_Start(&hcan1) != HAL_OK)
	{
		/* Start Error */
		Error_Handler();
	}

	/* Activate CAN RX notification */
	if (HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
	{
		/* Notification Error */
		Error_Handler();
	}

	
	/* CAN_CH2 Filter */
	sFilterConfig2.FilterBank = 0;
	sFilterConfig2.FilterMode = CAN_FILTERMODE_IDMASK;
	sFilterConfig2.FilterScale = CAN_FILTERSCALE_16BIT;
	sFilterConfig2.FilterIdHigh = 0x0000;
	sFilterConfig2.FilterIdLow = 0x0000;
	sFilterConfig2.FilterMaskIdHigh = 0x0000;
	sFilterConfig2.FilterMaskIdLow = 0x0000;
	sFilterConfig2.FilterFIFOAssignment = CAN_RX_FIFO0;
	sFilterConfig2.FilterActivation = ENABLE;
	sFilterConfig2.SlaveStartFilterBank = 0; //14;

	if (HAL_CAN_ConfigFilter(&hcan2, &sFilterConfig2) != HAL_OK)
	{
		/* Filter configuration Error */
		Error_Handler();
	}

	/* Can Start */
	if (HAL_CAN_Start(&hcan2) != HAL_OK)
	{
		/* Start Error */
		Error_Handler();
	}

	/* Activate CAN RX notification */
	if (HAL_CAN_ActivateNotification(&hcan2, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
	{
		/* Notification Error */
		Error_Handler();
	}

	mprintf("Can Ready!!\r\n");
}

/**
  * @brief  Transmission Mailbox 0 complete callback.
  * @param  hcan pointer to a CAN_HandleTypeDef structure that contains
  *         the configuration information for the specified CAN.
  * @retval None
  */
void HAL_CAN_TxMailbox0CompleteCallback(CAN_HandleTypeDef *hcan)
{
  //PRINTF_CAN_TX("%d MB0 Complete\r\n", HAL_GetTick());
}

/**
  * @brief  Transmission Mailbox 1 complete callback.
  * @param  hcan pointer to a CAN_HandleTypeDef structure that contains
  *         the configuration information for the specified CAN.
  * @retval None
  */
void HAL_CAN_TxMailbox1CompleteCallback(CAN_HandleTypeDef *hcan)
{
  //PRINTF_CAN_TX("%d MB1 Complete\r\n", HAL_GetTick());
}

/**
  * @brief  Transmission Mailbox 2 complete callback.
  * @param  hcan pointer to a CAN_HandleTypeDef structure that contains
  *         the configuration information for the specified CAN.
  * @retval None
  */
void HAL_CAN_TxMailbox2CompleteCallback(CAN_HandleTypeDef *hcan)
{
  //PRINTF_CAN_TX("%d MB2 Complete\r\n", HAL_GetTick());
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *CanHandle)
{
	uint8_t               RxData1[CAN_MAX_SIZE] = {0,};	/* CAN1_RX Buffer Create */
	uint8_t               RxData2[CAN_MAX_SIZE] = {0,}; /* CAN2_RX Buffer Create */
	
	//mprintf("%s [%d]\r\n", __FUNCTION__, cnt++);
	if (CanHandle->Instance == CAN1)
	{
		/* Get CAN_CH1_RX message */
		//HAL_NVIC_DisableIRQ(CAN1_RX0_IRQn);
		if (HAL_CAN_GetRxMessage(CanHandle, CAN_RX_FIFO0, &RxHeader1, RxData1) != HAL_OK)
		{
			/* Reception Error */
			//Error_Handler();
			PRINTF_ERROR("[CAN_CH1] Reception Error\r\n");
		}
		else
		{
			if(Com_Id_Setting_Flag == ATC1_COM_ID)
			{
				if((RxHeader1.StdId == CAN_ATC_2_COM_ID) || (RxHeader1.StdId == CAN_ATO_COM_ID) || (RxHeader1.StdId == CAN_TEST_COM_ID))
				{
					CAN_RX_Save(FE_CAN_1, RxHeader1.StdId , RxData1); /* CAN_CH1 8Bytes Data Save */
				}
			}
			else if(Com_Id_Setting_Flag == ATC2_COM_ID)
			{
				if((RxHeader1.StdId == CAN_ATC_1_COM_ID) || (RxHeader1.StdId == CAN_ATO_COM_ID) || (RxHeader1.StdId == CAN_TEST_COM_ID))
				{
					CAN_RX_Save(FE_CAN_1, RxHeader1.StdId , RxData1); /* CAN_CH1 8Bytes Data Save */

				}
			}
			else if(Com_Id_Setting_Flag == ATO_COM_ID)
			{
				//if((RxHeader1.StdId == CAN_ATC_1_COM_ID) || (RxHeader1.StdId == CAN_ATC_2_COM_ID) || (RxHeader1.StdId == CAN_ACC_COM_ID))
				if((RxHeader1.StdId == CAN_ATC_COM_ID) || (RxHeader1.StdId == CAN_ACC_COM_ID))
				{
					CAN_RX_Save(FE_CAN_1, RxHeader1.StdId , RxData1); /* CAN_CH1 8Bytes Data Save */
				}
			}		
		}
		//HAL_NVIC_EnableIRQ(CAN1_RX0_IRQn);
	}
	else if (CanHandle->Instance == CAN2)
	{
		/* Get CAN_CH2_RX message */
		//HAL_NVIC_DisableIRQ(CAN1_RX0_IRQn);
		if (HAL_CAN_GetRxMessage(CanHandle, CAN_RX_FIFO0, &RxHeader2, RxData2) != HAL_OK)
		{
			/* Reception Error */
			//Error_Handler();
			PRINTF_ERROR("[CAN_CH2] Reception Error\r\n");
		}
		else
		{
			if((RxHeader2.StdId == CAN_DEC_COM_ID) && (Com_Id_Setting_Flag == ATO_COM_ID))
			{
				CAN_RX_Save(FE_CAN_2, RxHeader2.StdId , RxData2); /* CAN_CH1 8Bytes Data Save */
			}
		}
		//HAL_NVIC_EnableIRQ(CAN1_RX0_IRQn);
	}
}
void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan)
{
	mprintf("%s\r\n", __FUNCTION__);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : can1_tx_proc
|  BRIEF      : CAN_CH1 Send Task
|  PARAMETERS :	None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
#if 1
void can1_tx_proc(void)
{
	osStatus_t status;
	uint8_t msg[256] = {0,};

	/* Infinite loop */
	for(;;)
	{
		status = osMessageQueueGet(can_MsgQueueHandle, &msg, NULL, osWaitForever);

		if(status == osOK)
		{
			CAN_Send_Proc(msg);
		}
		else
		{
			//error
		}
	}
}
#else	// original
void can1_tx_proc(void)
{

  osStatus_t status;
  uint8_t msg[256] = {0,};
  
  /* Infinite loop */
  for(;;)
  {
	if(Can1_Startflag == 0U)
	{
		status = osMessageQueueGet(can_MsgQueueHandle, &msg, NULL, 0U);
		if(status == osOK)
		{
			Can1_Startflag = 1U;	/* SPI_RX Msg put Ok -> Can1_Starflag Seetting */
		}
		else
		{
			osDelay(1);
		}
	}
	else
	{
		/* CAN_TX Logic */
		CAN_Send_Proc(msg);
	}
  }
  /* USER CODE END stsk_can01_tx */
}
#endif
/*---------------------------------------------------------------------------
|  FUNCTIONS  : dec_can_tx_proc
|  BRIEF      : CAN_CH1 DEC_Data Send Task
|  PARAMETERS :	None
|  RETURNS    : None
|  Memo		  : DEC_Data 	-> ATO_COM(CAN_CH2)
|  				ATO_COM		-> ATC_COM#1, #2(CAN_CH1)
+----------------------------------------------------------------------------*/
void dec_can_tx_proc(void)
{
	osStatus_t status;
	uint8_t msg[256] = {0,};

	/* Infinite loop */
	for(;;)
	{
		if(Dec_To_Atc_Startflag == 0U)
		{
			status = osMessageQueueGet(can_dec_MsgQueueHandle, &msg, NULL, 0U);
			if(status == osOK)
			{
				Dec_To_Atc_Startflag = 1U;	/* SPI_RX Msg put Ok -> Can1_Starflag Seetting */
			}
			else
			{
				osDelay(1);
			}	 
		}
		else
		{
			CAN_DecData_Send_Proc(msg);
		}
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : can1_rx_proc
|  BRIEF      : CAN_CH1 Receive Task
|  PARAMETERS :	None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void can1_rx_proc(void)
{

  uint32_t id;
  uint8_t data[8] = {0, };
  uint8_t can_rx_select_flag = 0U;
  
  /* Infinite loop */
  for(;;)
  {
	 if(CAN_RX_Empty(FE_CAN_1) == 0U) /* Receive buffer is not empty */
	 {
	 	CAN_RX_Load(FE_CAN_1, &id, data); /* Load data from the receive buffer */
	 	can_rx_select_flag = CAN_Rx_Select(data, id);	/* Can Select oK?? */

	 	if(can_rx_select_flag != 0U)	/* Can Select oK -> CAN_RX Packet Data Save */
		{
		 	CAN_Pkt_Save(can_rx_select_flag, id);
		}
	 }
	 else
	 {
	 	osDelay(1);
	 }
 }
  /* USER CODE END st_can1_rx */
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : can2_rx_proc
|  BRIEF      : CAN_CH2 Receive Task
|  PARAMETERS :	None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void can2_rx_proc(void)
{

 uint32_t id;
 uint8_t data[8];
 uint8_t can_rx_select_flag = 0U;

 /* Infinite loop */
 for(;;)
 {
	 if (CAN_RX_Empty(FE_CAN_2) == 0U) /* Receive buffer is not empty */
	 {
		 if(Com_Id_Setting_Flag == ATO_COM_ID)
		 {
			 CAN_RX_Load(FE_CAN_2, &id, data); /* Load data from the receive buffer */
			 
			 can_rx_select_flag = CAN_Rx_Ato_Select(data, id);
		 
			 if(can_rx_select_flag != 0U)
			 {
				 CAN_Pkt_Save(can_rx_select_flag, id);
			 }
		 }
	 }
	 else
	 {
		 osDelay(1);
	 }
 }
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_Send_Proc
|  BRIEF      : CAN_CH1 Send Function
|  PARAMETERS : can_data(SPI_RX Msg put -> CAN_TX Msg get flag)
|  RETURNS    : None
|  ETC        : can_Data[COM_DATA_TYPE]
|				0: ATC_CPU1_TO_ATC_CPU2 1: ATC_CPU2_TO_ATC_CPU1 2: ATC_TO_ATO
|				3: ATO_TO_ATC	6: CPU_TO_TEST	7: TEST_TO_CPU
+----------------------------------------------------------------------------*/
void CAN_Send_Proc(uint8_t *can_data)
{

	static CAN_HandleTypeDef *phcan = &hcan1;
	static uint32_t can_sid = 0;
	static uint8_t frame_send_time = 0;
	static uint8_t status = 0;
	static uint8_t can_ch = CAN_CH1;
	void *send_src;
	uint8_t i, j;
	int32_t	ret = 0;
	
	switch(can_data[COM_DATA_TYPE])
	{
		case    CPU1_to_CPU2:	/* ATC_COM1 -> ATC_COM2 */
		case	CPU2_to_CPU1:	/* ATC_COM2 -> ATC_COM1 */
								frame_send_time = (uint8_t)(sizeof(typeCAN_ATC1_2) / (unsigned int)8);
								ATC_TO_ATC_Setting_Proc(can_data);
								send_src = atc_to_atc_send_soc;
								break;
									
		case 	ATC_to_ATO:		/* ATC_COM -> ATO_COM */
								frame_send_time = (uint8_t)(sizeof(typeCAN_ATC_TO_ATO) / (unsigned int)8);
								ATC_TO_ATO_Setting_Proc(can_data);
								send_src = atc_to_ato_send_soc;
								break;
									
		case	CPU_to_TEST:	/* ATC_COM -> TEST */
								frame_send_time = (uint8_t)(sizeof(typeCAN_ATC_TO_TEST) / (unsigned int)8);
								ATC_TO_TEST_Setting_Proc(can_data);
								send_src = atc_to_test_send_soc;
								break;

		case 	ATO_to_ATC:		/* ATO_COM -> ATC_COM */
								frame_send_time = (uint8_t)(sizeof(typeCAN_ATO_TO_ATC) / (unsigned int)8);
								ATO_TO_ATC_Setting_Proc(can_data);
								send_src = ato_to_atc_send_soc;
								break;

		case	Accelerometer:	/* ATP_COM -> ATO_MEM */
								frame_send_time = (uint8_t)(sizeof(typeCAN_ACC) / (unsigned int)8);
								ACC_TO_ATO_Setting_Proc(can_data);
								send_src = acc_to_ato_send_soc;
								break;
		default :
								break;

	}
	
	/* CAN_TX ID Setting */
	can_sid = Can_Id_Setting_Proc(can_data[COM_DATA_TYPE]);
	if(can_sid == 0)
	{
		/* Data type errot received SPI */
		PRINTF_ERROR("[CAN_TX] DATA TYPE(%d) ERROR\r\n", can_data[COM_DATA_TYPE]);
		ret = -1;
	}
	else
	{
#if 0
		/* CAN data send */
		for(i = 0 ; i < frame_send_time ; i++)
		{
			/* Send CAN data (8byte) */
			status = SendData(phcan, (send_src+(i*8)), can_sid, can_ch);

			/* Send error */
			if(status != 0U)
			{
				PRINTF_ERROR("[CAN_TX] Send error (ID:%03X, Pkt:%d, TxMailBox1:%d)\r\n", can_sid, i, TxMailBox1);
				ret = -1;
				break;
			}
			//osDelay(1);
		}
#else
		/* CAN data send */
		for(i = 0 ; i < frame_send_time ; i++)
		{
			for(j = 0; j < 3; j++)
			{
				/* Send CAN data (8byte) */
				status = SendData(phcan, (send_src+(i*8)), can_sid, can_ch);
				if(status == 0) break;

				osDelay(1);
			}

			/* Send error */
			if(status != 0U)
			{
				PRINTF_ERROR("[CAN_TX] Send error (ID:%03X, Pkt:%d, TxMailBox1:%d)\r\n", can_sid, i, TxMailBox1);
				ret = -1;
				break;
			}
			//osDelay(1);
		}
#endif
	}

	/* result */
	if(ret == 0)
	{
		/* LED toggle */
		HAL_GPIO_TogglePin(CAN1_TX_LED_GPIO_Port, CAN1_TX_LED_Pin);

		/* Debug message */
		if ((com_flag & COM_FLAG_CAN_TX) == COM_FLAG_CAN_TX)
		{
			Can_Tx_Debug_Proc((uint8_t)can_data[COM_DATA_TYPE]);
		}
	}

	Can1_Startflag = 0U;	/* CAN_CH1 Start Flag Clear.. */
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_DecData_Send_Proc
|  BRIEF      : DEC Data -> ATO_MEM -> ATC#1, ATC#2 CAN_CH1 Send Function
|  PARAMETERS : dec_data(CAN_CH2_RX DEC Data)
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void CAN_DecData_Send_Proc(uint8_t *dec_data)
{
	static CAN_HandleTypeDef *phcan = &hcan2;
	void *send_src;
	uint32_t can_sid;
	uint8_t can_ch = CAN_CH2;
	uint32_t crc;
	static uint8_t status = 0;
	static uint8_t dec_send_time = 0;
	static uint8_t dec_send_count = 0;
	
	dec_send_time = (uint8_t)(sizeof(typeCAN_ATO_TO_DEC) / (unsigned int)8);
	
	/* DEC -> ATO_COM(CAN_CH2 RX) ATO_COM -> ATC#1, ATC#2(CAN_CH1 TX) */
	ato_to_dec_send_soc = &ATO_To_DEC_TxBuf;
	
	if(dec_send_count == 0)
	{
		Transmit_ATO_TO_DEC_Update(dec_data);
		send_src = ato_to_dec_send_soc;
	}
	else
	{
		send_src = (uint8_t *)&ATO_To_DEC_TxBuf + (dec_send_count*(uint8_t)8);
	}

	/* CRC32 Calculartion */
	crc = Csin_update_crc(crc32_init_val_csin, (uint8_t *)ato_to_dec_send_soc, sizeof(typeCAN_ATO_TO_DEC) - (uint32_t)4);
	ATO_To_DEC_TxBuf.frame_last.crc32val = crc;
	
	/* CAN_Tx Id Setting */
	can_sid = Can_Id_Setting_Proc((uint8_t)dec_data[COM_DATA_TYPE]);

	/* CAN_TX Data Send */
	status = SendData(phcan, send_src, can_sid, can_ch);
	
	if(status == 0) /* CAN_TX Ok */
	{
		dec_send_count++;
	}
	else	/* CAN_TX Fail */
	{
		PRINTF_ERROR("[DEC_CAN_TX] TX Fail\r\n");
	}
	
	if(dec_send_count == dec_send_time)
	{
		if ((com_flag & COM_FLAG_CAN_TX) == COM_FLAG_CAN_TX)
		{
			HEXA_View_new((uint8_t *)"[DEC_CAN_TX] SEND_DATA", (uint8_t *)&ATO_To_DEC_TxBuf, ATO_TO_DEC_SIZE ,8);
		}
		HAL_GPIO_TogglePin(CAN2_TX_LED_GPIO_Port, CAN2_TX_LED_Pin);
		dec_send_count = 0;
		Dec_To_Atc_Startflag = 0U;
	}
}
/*------------------------------------------------------------------------------------------------
|  FUNCTIONS  : Can_Id_Setting_Proc
|  BRIEF      : CAN_TX ID Setting
|  PARAMETERS : id_setting(0: ATC#2_COM_ID 0x410, 1: ATC#1_COM_ID 0x400,
|						   2: ATO_COM_ID 0x100, 6: TEST_COM_ID 0x200)
|				dec_atc_com : DEC Data Can_tx ATC#1 ? ATC#2 ? Setting flag(0: ATC#1, 1: ATC#2)
|  RETURNS    : sid	: CAN_TX Id Setting Return
+-------------------------------------------------------------------------------------------------*/
uint32_t Can_Id_Setting_Proc(uint8_t id_setting)
{
	uint32_t sid = 0;
	
	switch(id_setting)
	{
		case CPU1_to_CPU2	: 
									sid = CAN_ATC_1_COM_ID;
									break;
		case CPU2_to_CPU1	:											
									sid = CAN_ATC_2_COM_ID;
									break;
		case ATC_to_ATO 	: 	
									//sid	= CAN_ATC_1_COM_ID;
									sid = CAN_ATC_COM_ID;
									break;
		case CPU_to_TEST 	: 	
									if(Com_Id_Setting_Flag == ATC1_COM_ID)
									{
										//sid	= CAN_ATC_1_COM_ID;
										sid	= 0x430;
									}
									if(Com_Id_Setting_Flag == ATC2_COM_ID)
									{
										//sid	= CAN_ATC_2_COM_ID;
										sid	= 0x440;
									}
									break;
		case ATO_to_ATC 	:
		case ATO_to_DEC		:
									sid	= CAN_ATO_COM_ID;
									break;
		case Accelerometer	:
									sid	= CAN_ACC_COM_ID;
									break;
		default				:
									break;

	}
	
	return sid;
}
/*----------------------------------------------------------
|  FUNCTIONS  : SendData
|  BRIEF      : CAN_TX Function
|  PARAMETERS : hcanx(can1 or can2 HandleType)
|				buf(can_tx buffer)
|				sid(can tx id setting)
|				can_ch(can tx ch1 or ch2)
|  RETURNS    : ret(0: CAN_TX OK, 1: CAN_TX FAIL)
+------------------------------------------------------------*/
#if 0
uint8_t SendData (CAN_HandleTypeDef *hcanx, uint8_t *buf, uint16_t sid, uint8_t can_ch)
{
	CAN_TxHeaderTypeDef Tx1Header;
	CAN_TxHeaderTypeDef Tx2Header;
	uint8_t ret = 0;
	uint32_t break_cnt = 0;

	if(can_ch == CAN_CH1)
	{
		Tx1Header.StdId = sid;
		Tx1Header.RTR = CAN_RTR_DATA;
		Tx1Header.IDE = CAN_ID_STD;
		Tx1Header.DLC = 8;
		Tx1Header.TransmitGlobalTime = DISABLE;

		//test
#if 1
		if(HAL_CAN_GetTxMailboxesFreeLevel(&hcan1) == 0U)
		{
			break_cnt++;
			if(break_cnt > break_cnt_max)
			{
				break;
			}

			uint16_t idx = 0;
			for(idx = 0; idx < 16000 < idx++)
			{
				__NOP();
			}
			
		}
#else
		do
		{
			TxMailBox1 = HAL_CAN_GetTxMailboxesFreeLevel(&hcan1);
			break_cnt++;
			if(break_cnt > break_cnt_max)
			{
				break;
			}

			
		} while(TxMailBox1 != 3U);
//		} while(TxMailBox1 == 0U);
#endif
		if(HAL_CAN_AddTxMessage(hcanx, &Tx1Header, buf, &TxMailBox1) != HAL_OK)
		{
			PRINTF_ERROR("[CAN%d_TX] CAN error code(%08X)\n", (can_ch+1U), hcanx->ErrorCode);
			ret = 1;
		}
	}
	else if(can_ch == CAN_CH2)
	{
		Tx2Header.StdId = sid;
		Tx2Header.RTR = CAN_RTR_DATA;
		Tx2Header.IDE = CAN_ID_STD;
		Tx2Header.DLC = 8;
		Tx2Header.TransmitGlobalTime = DISABLE;

		do
		{
			TxMailBox2 = HAL_CAN_GetTxMailboxesFreeLevel(&hcan2);
			break_cnt++;
			if(break_cnt > break_cnt_max)
			{
				break;
			}
		} while(TxMailBox2 != 3U);
		
		if(HAL_CAN_AddTxMessage(hcanx, &Tx2Header, buf, &TxMailBox2) != HAL_OK)
		{
			PRINTF_ERROR("[CAN%d_TX] CAN error code(%08X)\n", (can_ch+1U), hcanx->ErrorCode);
			ret = 1;
		}
	}
	
	return ret;
}
#else
uint8_t SendData (CAN_HandleTypeDef *hcanx, uint8_t *buf, uint16_t sid, uint8_t can_ch)
{
	CAN_TxHeaderTypeDef TxHeader;
	uint32_t TxMailBox = 0;
	uint8_t ret = 0;

	TxHeader.StdId = sid;
	TxHeader.IDE = CAN_ID_STD;
	TxHeader.RTR = CAN_RTR_DATA;
	TxHeader.DLC = 8;
	TxHeader.TransmitGlobalTime = DISABLE;

	while (HAL_CAN_GetTxMailboxesFreeLevel(hcanx) < 2) {
	    osThreadYield();
	}

	if(HAL_CAN_AddTxMessage(hcanx, &TxHeader, buf, &TxMailBox) != HAL_OK)
	{
		PRINTF_ERROR("[CAN%d_TX] CAN error code(%08X)\n", (can_ch+1U), hcanx->ErrorCode);
		ret = 1;
	}

	return ret;
}
#endif
/*----------------------------------------------------------
|  FUNCTIONS  : ATC_TO_ATC_Setting_Proc
|  BRIEF      : ATC -> ATC CAN_TX Data Setting Function
|  PARAMETERS : com_setting(SPI_RX -> CAN_TX Logic Msg Put)
|  RETURNS    : None
|  MEMO		  : Buffer Setting, Seq_Cnt++, CRC32 Calculation
+------------------------------------------------------------*/
void ATC_TO_ATC_Setting_Proc(uint8_t *com_setting)
{
	static uint8_t atc_atc_wd_cnt = 0;
	uint32_t atc_atc_calc_crc = 0;

	/* update packet  Create*/
	atc_to_atc_send_soc = &ATC_COM_1_2_TxBuf;	

	Transmit_ATC_COM1_2_Update(com_setting);

	/* ATC_COM_TO_ATC_COM TX Sequence Number */
	ATC_COM_1_2_TxBuf.frame1.seq_num = atc_atc_wd_cnt;
	atc_atc_wd_cnt++;
	atc_atc_wd_cnt %= CAN_SEQ_NUM;
	
	/* CRC32 Calculartion */
	atc_atc_calc_crc = Csin_update_crc(crc32_init_val_csin, (uint8_t *)atc_to_atc_send_soc, sizeof(typeCAN_ATC1_2) - (uint32_t)4);
	ATC_COM_1_2_TxBuf.frame_last.crc32val = atc_atc_calc_crc;
}
/*----------------------------------------------------------
|  FUNCTIONS  : ATC_TO_ATO_Setting_Proc
|  BRIEF      : ATC -> ATO CAN_TX Data Setting Function
|  PARAMETERS : com_setting(SPI_RX -> CAN_TX Logic Msg Put)
|  RETURNS    : None
|  MEMO		  : Buffer Setting, Seq_Cnt++, CRC32 Calculation
+------------------------------------------------------------*/
void ATC_TO_ATO_Setting_Proc(uint8_t *com_setting)
{
	static uint8_t atc_ato_wd_cnt = 0;
	uint32_t atc_ato_calc_crc = 0;
	
	/* update packet */
	atc_to_ato_send_soc = &ATC_To_ATO_TxBuf;
	
	Transmit_ATC_TO_ATO_Update(com_setting);
	
	/* ATC_COM_TO_ATO_COM TX Sequence Number */
	ATC_To_ATO_TxBuf.frame1.seq_num = atc_ato_wd_cnt;
	atc_ato_wd_cnt++;
	atc_ato_wd_cnt %= CAN_SEQ_NUM;
	
	/* CRC32 Calculartion */
	atc_ato_calc_crc = Csin_update_crc(crc32_init_val_csin, (uint8_t *)atc_to_ato_send_soc, sizeof(typeCAN_ATC_TO_ATO) - (uint32_t)4);
	ATC_To_ATO_TxBuf.frame_last.crc32val = atc_ato_calc_crc; 
}
/*----------------------------------------------------------
|  FUNCTIONS  : ATC_TO_TEST_Setting_Proc
|  BRIEF      : ATC -> TEST CAN_TX Data Setting Function
|  PARAMETERS : com_setting(SPI_RX -> CAN_TX Logic Msg Put)
|  RETURNS    : None
|  MEMO		  : Buffer Setting, Seq_Cnt++, CRC32 Calculation
+------------------------------------------------------------*/
void ATC_TO_TEST_Setting_Proc(uint8_t *com_setting)
{
	static uint8_t atc_test_wd_cnt = 0;
	uint32_t atc_test_calc_crc = 0;

	/* update packet Create*/
	atc_to_test_send_soc = &ATC_To_TEST_TxBuf;	

	Transmit_ATC_TO_TEST_Update(com_setting);

	/* ATC_COM_TO_TEST TX Sequence Number */
	ATC_To_TEST_TxBuf.frame1.seq_num = atc_test_wd_cnt;
	atc_test_wd_cnt++;
	atc_test_wd_cnt %= CAN_SEQ_NUM;
	
	/* CRC32 Calculartion */
	atc_test_calc_crc = Csin_update_crc(crc32_init_val_csin, (uint8_t *)atc_to_test_send_soc, sizeof(typeCAN_ATC_TO_TEST) - (uint32_t)4);
	ATC_To_TEST_TxBuf.frame_last.crc32val = atc_test_calc_crc;
}
/*----------------------------------------------------------
|  FUNCTIONS  : ATO_TO_ATC_Setting_Proc
|  BRIEF      : ATO -> ATC CAN_TX Data Setting Function
|  PARAMETERS : com_setting(SPI_RX -> CAN_TX Logic Msg Put)
|  RETURNS    : None
|  MEMO		  : Buffer Setting, Seq_Cnt++, CRC32 Calculation
+------------------------------------------------------------*/
void ATO_TO_ATC_Setting_Proc(uint8_t *com_setting)
{

	static uint8_t ato_atc_wd_cnt = 0;
	uint32_t ato_atc_calc_crc = 0;

	/* update packet Create*/
	ato_to_atc_send_soc = &ATO_To_ATC_TxBuf;	

	Transmit_ATO_TO_ATC_Update(com_setting);

	/* ATO_COM_TO_ATC_COM TX Sequence Number */
	ATO_To_ATC_TxBuf.frame1.seq_num = ato_atc_wd_cnt;
	ato_atc_wd_cnt++;
	ato_atc_wd_cnt %= CAN_SEQ_NUM;
	
	/* CRC32 Calculartion */
	ato_atc_calc_crc = Csin_update_crc(crc32_init_val_csin, (uint8_t *)ato_to_atc_send_soc, sizeof(typeCAN_ATO_TO_ATC) - (uint32_t)4);
	ATO_To_ATC_TxBuf.frame_last.crc32val = ato_atc_calc_crc;


}
/*----------------------------------------------------------
|  FUNCTIONS  : ATO_TO_ATC_Setting_Proc
|  BRIEF      : ATO -> ATC CAN_TX Data Setting Function
|  PARAMETERS : com_setting(SPI_RX -> CAN_TX Logic Msg Put)
|  RETURNS    : None
|  MEMO		  : Buffer Setting, Seq_Cnt++, CRC32 Calculation
+------------------------------------------------------------*/
void ACC_TO_ATO_Setting_Proc(uint8_t *com_setting)
{

	static uint8_t acc_ato_wd_cnt = 0;
	uint32_t acc_ato_calc_crc = 0;

	/* update packet Create*/
	acc_to_ato_send_soc = &ACC_To_ATO_TxBuf;	

	Transmit_ACC_TO_ATO_Update(com_setting);

	/* ATO_COM_TO_ATC_COM TX Sequence Number */
	ACC_To_ATO_TxBuf.frame1.seq_num = acc_ato_wd_cnt;
	acc_ato_wd_cnt++;
	acc_ato_wd_cnt %= CAN_SEQ_NUM;
	
	/* CRC32 Calculartion */
	acc_ato_calc_crc = Csin_update_crc(crc32_init_val_csin, (uint8_t *)acc_to_ato_send_soc, sizeof(typeCAN_ACC) - (uint32_t)4);
	ACC_To_ATO_TxBuf.frame_last.crc32val = acc_ato_calc_crc;
}
/*----------------------------------------------------------
|  FUNCTIONS  : Transmit_ATC_COM1_2_Update
|  BRIEF      : ATC -> ATC Header, SPI_RXData Memcpy Function
|  PARAMETERS : update_setting(SPI_RX -> CAN_TX Logic Msg Put)
|  RETURNS    : None
+------------------------------------------------------------*/
void Transmit_ATC_COM1_2_Update(uint8_t *update_setting)
{

	static uint8_t can_data_flag = 0U;
	uint8_t offset_flag = 0U;

	/* ATC_COM Header Setting */
	if(Com_Id_Setting_Flag == ATC1_COM_ID)	/* ATC_COM #1 */
	{
		ATC_COM_1_2_TxBuf.frame1.com_header1 = ATC_COM1_Soc_Header;			/* Source Header -> 0x40 */
		ATC_COM_1_2_TxBuf.frame_last.com_header10 = ATC_COM1_Soc_Header;
		
		ATC_COM_1_2_TxBuf.frame1.destination_header1 = ATC_COM2_Det_Header;	/* Destination Header -> 0x41 */
		ATC_COM_1_2_TxBuf.frame_last.destiantion_header10 = ATC_COM2_Det_Header;
	}
	else if(Com_Id_Setting_Flag == ATC2_COM_ID)	/* ATC_COM #2 */
	{
		ATC_COM_1_2_TxBuf.frame1.com_header1 = ATC_COM2_Soc_Header;			/* Source Header -> 0x41 */
		ATC_COM_1_2_TxBuf.frame_last.com_header10 = ATC_COM2_Soc_Header;

		ATC_COM_1_2_TxBuf.frame1.destination_header1 = ATC_COM1_Det_Header;	/* Destination Header -> 0x40 */
		ATC_COM_1_2_TxBuf.frame_last.destiantion_header10 = ATC_COM1_Det_Header;
	}

	/* Total Packet Setting */
	ATC_COM_1_2_TxBuf.frame1.total_packet = ATC1_2_TOTAL_PACKET;
	ATC_COM_1_2_TxBuf.frame_last.total_packet2 = ATC1_2_TOTAL_PACKET;
	
	/* Current_Packet Setting */	
	ATC_COM_1_2_TxBuf.frame1.current_packet1 = 0x01;
	ATC_COM_1_2_TxBuf.frame_last.current_packet10 = ATC1_2_TOTAL_PACKET;

	/* CAN_TX_Buffer -> SPI_RX Data */
	ATC_COM_1_2_TxBuf.frame1.data_type = update_setting[4];
	ATC_COM_1_2_TxBuf.frame1.destination_bd = update_setting[3];
	ATC_COM_1_2_TxBuf.frame1.dummy_data_size = 0U;
	
	/* SPI_RX Data -> CAN_TX Data Memory Copy */
	for(can_data_flag = 0U; can_data_flag < (ATC1_2_TOTAL_PACKET-2U); can_data_flag++)
	{
		memcpy(ATC_COM_1_2_TxBuf.frame_data[can_data_flag].spi_rx_data, &update_setting[offset_flag], 8);
		offset_flag = (offset_flag + 8U);
	}
}
/*----------------------------------------------------------
|  FUNCTIONS  : Transmit_ATC_TO_ATO_Update
|  BRIEF      : ATC -> ATO Header, SPI_RXData Memcpy Function
|  PARAMETERS : update_setting(SPI_RX -> CAN_TX Logic Msg Put)
|  RETURNS    : None
+------------------------------------------------------------*/
void Transmit_ATC_TO_ATO_Update(uint8_t *update_setting)
{

	static uint8_t can_data_flag = 0U;
	uint8_t offset_flag = 0U;

	/* ATC_COM Header Setting */
	if(Com_Id_Setting_Flag == ATC1_COM_ID)	/* ATC_COM #1 */
	{
		ATC_To_ATO_TxBuf.frame1.com_header1 = ATC_COM1_Soc_Header;		 /* Source Header -> 0x40 */
		ATC_To_ATO_TxBuf.frame_last.com_header10 = ATC_COM1_Soc_Header;	 /* Destination Header -> 0x10 */
	}
	else if(Com_Id_Setting_Flag == ATC2_COM_ID)	/* ATC_COM #2 */
	{
		ATC_To_ATO_TxBuf.frame1.com_header1 = ATC_COM2_Soc_Header;
		ATC_To_ATO_TxBuf.frame_last.com_header10 = ATC_COM2_Soc_Header;	
	}
	ATC_To_ATO_TxBuf.frame1.destination_header1 = ATO_COM_Det_Header;
	ATC_To_ATO_TxBuf.frame_last.destiantion_header10 = ATO_COM_Det_Header;

	/* Total Packet Setting */
	ATC_To_ATO_TxBuf.frame1.total_packet = ATC_ATO_TOTAL_PACKET;
	ATC_To_ATO_TxBuf.frame_last.total_packet2 = ATC_ATO_TOTAL_PACKET;
	
	/* Current_Packet Setting */
	ATC_To_ATO_TxBuf.frame1.current_packet1 = 0x01;
	ATC_To_ATO_TxBuf.frame_last.current_packet10 = ATC_ATO_TOTAL_PACKET;
	
	/* CAN_TX_Buffer -> SPI_RX Data */
	ATC_To_ATO_TxBuf.frame1.data_type = update_setting[4];
	ATC_To_ATO_TxBuf.frame1.destination_bd = update_setting[3];
	ATC_To_ATO_TxBuf.frame1.dummy_data_size = 0U;
	
	/* SPI_RX Data -> CAN_TX Data Memory Copy */
	for(can_data_flag = 0U; can_data_flag < (ATC_ATO_TOTAL_PACKET-2U); can_data_flag++)
	{
		memcpy(&ATC_To_ATO_TxBuf.frame_data[can_data_flag].spi_rx_data,&update_setting[offset_flag], 8);
		offset_flag = (offset_flag + 8U);
	}		
}
/*----------------------------------------------------------
|  FUNCTIONS  : Transmit_ATC_TO_TEST_Update
|  BRIEF      : ATC -> TEST Header, SPI_RXData Memcpy Function
|  PARAMETERS : update_setting(SPI_RX -> CAN_TX Logic Msg Put)
|  RETURNS    : None
+------------------------------------------------------------*/
void Transmit_ATC_TO_TEST_Update(uint8_t *update_setting)
{

	static uint8_t can_data_flag = 0U;
	uint8_t offset_flag = 0U;
	
	/* ATC_COM Header Setting */
	if(Com_Id_Setting_Flag == ATC1_COM_ID)	/* ATC_COM #1 */
	{
		ATC_To_TEST_TxBuf.frame1.com_header1 = ATC_COM1_Soc_Header;
		ATC_To_TEST_TxBuf.frame_last.com_header10 = ATC_COM1_Soc_Header;
		
		ATC_To_TEST_TxBuf.frame1.destination_header1 = 0x20;
		ATC_To_TEST_TxBuf.frame_last.destiantion_header10 = 0x20;
	}
	else if(Com_Id_Setting_Flag == ATC2_COM_ID)	/* ATC_COM #2 */
	{
		ATC_To_TEST_TxBuf.frame1.com_header1 = ATC_COM2_Soc_Header;
		ATC_To_TEST_TxBuf.frame_last.com_header10 = ATC_COM2_Soc_Header;

		ATC_To_TEST_TxBuf.frame1.destination_header1 = 0x20;
		ATC_To_TEST_TxBuf.frame_last.destiantion_header10 = 0x20;	
	}

	/* Total Packet  */	
	ATC_To_TEST_TxBuf.frame1.total_packet = ATC_TEST_TOTAL_PACKET;
	ATC_To_TEST_TxBuf.frame_last.total_packet2 = ATC_TEST_TOTAL_PACKET;
	
	/* Frame  Packet */ 
	ATC_To_TEST_TxBuf.frame1.current_packet1 = 0x01;
	/* frame10 Current_packet*/
	ATC_To_TEST_TxBuf.frame_last.current_packet10 = ATC_TEST_TOTAL_PACKET;

	/* CAN_TX_Buffer -> SPI_RX Data */
	ATC_To_TEST_TxBuf.frame1.data_type = update_setting[4];
	ATC_To_TEST_TxBuf.frame1.destination_bd = update_setting[3];
	ATC_To_TEST_TxBuf.frame1.dummy_data_size = 0U;

	for(can_data_flag = 0U; can_data_flag < (ATC_TEST_TOTAL_PACKET-2U); can_data_flag++)
	{
		memcpy(&ATC_To_TEST_TxBuf.frame_data[can_data_flag].spi_rx_data,&update_setting[offset_flag], 8);
		offset_flag += 8U;
	}
}
/*----------------------------------------------------------
|  FUNCTIONS  : Transmit_ATO_TO_ATC_Update
|  BRIEF      : ATO -> ATC Header, SPI_RXData Memcpy Function
|  PARAMETERS : update_setting(SPI_RX -> CAN_TX Logic Msg Put)
|  RETURNS    : None
+------------------------------------------------------------*/
void Transmit_ATO_TO_ATC_Update(uint8_t *update_setting)
{

	static uint8_t can_data_flag = 0U;
	uint8_t offset_flag = 0U;
	
	/* ATC_COM Header Setting */
	ATO_To_ATC_TxBuf.frame1.com_header1 = ATO_COM_Soc_Header;
	ATO_To_ATC_TxBuf.frame_last.com_header10 = ATO_COM_Soc_Header;
	
	ATO_To_ATC_TxBuf.frame1.destination_header1 = ATC_COM1_Det_Header;
	ATO_To_ATC_TxBuf.frame_last.destiantion_header10 = ATC_COM1_Det_Header;

	/* Total Packet */	
	ATO_To_ATC_TxBuf.frame1.total_packet = ATO_ATC_TOTAL_PACKET;
	ATO_To_ATC_TxBuf.frame_last.total_packet2 = ATO_ATC_TOTAL_PACKET;
	
	/* Header Cuerrent_Packet */ 
	ATO_To_ATC_TxBuf.frame1.current_packet1 = 0x01;

	/* Tail Current_packet*/
	ATO_To_ATC_TxBuf.frame_last.current_packet10 = ATO_ATC_TOTAL_PACKET;

	/* CAN_TX_Buffer -> SPI_RX Data */
	ATO_To_ATC_TxBuf.frame1.data_type = update_setting[4];
	ATO_To_ATC_TxBuf.frame1.destination_bd = update_setting[3];
	ATO_To_ATC_TxBuf.frame1.dummy_data_size = 4U;
	
	/* CPU Data Memory Copy, can_data_flag  -> Header - Tail Packet Data*/
	for(can_data_flag = 0U; can_data_flag < (ATO_ATC_TOTAL_PACKET - 2U); can_data_flag++)
	{
		memcpy(&ATO_To_ATC_TxBuf.frame_data[can_data_flag].spi_rx_data, &update_setting[offset_flag], 8);
		offset_flag = (offset_flag + 8U);
	}
}
/*----------------------------------------------------------
|  FUNCTIONS  : Transmit_ATO_TO_DEC_Update
|  BRIEF      : ATC -> TEST Header, SPI_RXData Memcpy Function
|  PARAMETERS : update_setting(SPI_RX -> CAN_TX Logic Msg Put)
|  RETURNS    : None
+------------------------------------------------------------*/
void Transmit_ATO_TO_DEC_Update(uint8_t *update_setting)
{

	static uint8_t can_data_flag = 0U;
	uint8_t offset_flag = 0U;
	
	/* ATC_COM Header Setting */
	ATO_To_DEC_TxBuf.frame1.com_header1 = ATO_COM_Soc_Header;
	ATO_To_DEC_TxBuf.frame_last.com_header10 = ATO_COM_Soc_Header;
	
	ATO_To_DEC_TxBuf.frame1.destination_header1 = DEC_Det_Header;
	ATO_To_DEC_TxBuf.frame_last.destiantion_header10 = DEC_Det_Header;

	/* Total Packet  */	
	ATO_To_DEC_TxBuf.frame1.total_packet = ATO_DEC_TOTAL_PACKET;
	ATO_To_DEC_TxBuf.frame_last.total_packet2 = ATO_DEC_TOTAL_PACKET;
	
	/* Frame  Packet */ 
	ATO_To_DEC_TxBuf.frame1.current_packet1 = 0x01;
	/* frame10 Current_packet*/
	ATO_To_DEC_TxBuf.frame_last.current_packet10 = ATO_DEC_TOTAL_PACKET;

	/* CAN_TX_Buffer -> SPI_RX Data */
	ATO_To_DEC_TxBuf.frame1.data_type = update_setting[4];
	ATO_To_DEC_TxBuf.frame1.destination_bd = update_setting[3];
	ATO_To_DEC_TxBuf.frame1.dummy_data_size = 4U;

	for(can_data_flag = 0U; can_data_flag < (ATO_DEC_TOTAL_PACKET-2U); can_data_flag++)
	{
		memcpy(&ATO_To_DEC_TxBuf.frame_data[can_data_flag].spi_rx_data,&update_setting[offset_flag], 8);
		offset_flag += 8U;
	}
}
/*----------------------------------------------------------
|  FUNCTIONS  : Transmit_ACC_TO_DEC_Update
|  BRIEF      : ACC -> ATO Header, SPI_RXData Memcpy Function
|  PARAMETERS : update_setting(SPI_RX -> CAN_TX Logic Msg Put)
|  RETURNS    : None
+------------------------------------------------------------*/
void Transmit_ACC_TO_ATO_Update(uint8_t *update_setting)
{

	static uint8_t can_data_flag = 0U;
	uint8_t offset_flag = 0U;
	
	/* ATC_COM Header Setting */
	ACC_To_ATO_TxBuf.frame1.com_header1 = ATC_COM1_Soc_Header;
	ACC_To_ATO_TxBuf.frame_last.com_header10 = ATC_COM1_Soc_Header;
	
	ACC_To_ATO_TxBuf.frame1.destination_header1 = ATO_COM_Det_Header;
	ACC_To_ATO_TxBuf.frame_last.destiantion_header10 = ATO_COM_Det_Header;

	/* Total Packet  */	
	ACC_To_ATO_TxBuf.frame1.total_packet = ACC_TOTAL_PACKET;
	ACC_To_ATO_TxBuf.frame_last.total_packet2 = ACC_TOTAL_PACKET;
	
	/* Frame  Packet */ 
	ACC_To_ATO_TxBuf.frame1.current_packet1 = 1U;
	/* frame10 Current_packet*/
	ACC_To_ATO_TxBuf.frame_last.current_packet10 = ACC_TOTAL_PACKET;

	/* CAN_TX_Buffer -> SPI_RX Data */
	ACC_To_ATO_TxBuf.frame1.data_type = Accelerometer;
	ACC_To_ATO_TxBuf.frame1.destination_bd = 0x10;
	ACC_To_ATO_TxBuf.frame1.dummy_data_size = 3U;

	for(can_data_flag = 0U; can_data_flag < (ACC_TOTAL_PACKET - 2U); can_data_flag++)
	{
		memcpy(&ACC_To_ATO_TxBuf.frame_data[can_data_flag].spi_rx_data,&update_setting[offset_flag], 8);
		offset_flag += 8U;
	}
}

#if 0
/*----------------------------------------------------------
|  FUNCTIONS  : Make_CAN_transmit_data
|  BRIEF      : 
|  PARAMETERS : tx_buf (Buffer for CAN communication transmission)
|				data (Data packet to be sent via CAN communication)
|				size (Size of parameter "data")
|  RETURNS    : can_id (CAN ID)
+------------------------------------------------------------*/
uint32_t Make_CAN_transmit_data(uint8_t *tx_buf, uint8_t *data, uint16_t size)
{
	CAN_Header *header;
	CAN_Trailer *trailer;
	uint16_t total_size, dummy_size, frame_size;
	uint16_t offset;
	uint32_t can_id;

	/* Frame size */
	dummy_size = (8U - (size % 8U)) % 8U;
	total_size = 16U + size + dummy_size;	// 16U : frame header&trailer
	frame_size = total_size / 8U;	

	/* Transmit buffer clear */
	memset(tx_buf, 0, (frame_size*8));

	/* Frame header */
	offset = 0;
	header = tx_buf + (uint32_t)offset;
	header->source_header		= ;
	header->total_packet		= frame_size;
	header->current_packet		= 1U;
	header->destination_header	= ;
	header->data_type			= ;
	header->seq					= ;
	header->destination_board	= ;
	header->dummy_data_size		= dummy_size;

	/* Frame data */
	offset += sizeof(CAN_Header);
	memcpy((tx_buf + (uint32_t)offset), data, size);

	/* Frame trailer */
	offset += (size + dummy_size);
	trailer = tx_buf + (uint32_t)offset;
	trailer->source_header		= header.source_header;
	trailer->total_packet		= frame_size;
	trailer->current_packet		= frame_size;
	trailer->destination_header	= header.destination_header;

	/* Calculation CRC */
	trailer->crc = Csin_update_crc(crc32_init_val_csin, (uint8_t *)tx_buf, (uint32_t)(total_size - 4U));

	/* Set CAN ID */

	return can_id;
}
#endif

/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_PktVerify
|  BRIEF      : CAN_RX Packet Verity Function
|  PARAMETERS : verify_data
|				can_select(CAN_RX Buffer Select Flag)
|  RETURNS    : pkt_result(0 : Verify Fail, 1: Verify Success)
+----------------------------------------------------------------------------*/
uint8_t CAN_PktVerify(uint8_t *verify_data, uint8_t can_select)
{

	uint8_t	  pkt_size 	  = 0U;
	uint32_t  calc_crc32  = 0U;
	uint32_t  rcv_crc32   = 0U;
	uint8_t	  pkt_result  = CAN_PKT_SUCCESS;
	static uint8_t pkt_seq_no[21] = {0,};
	/* Packet Size Verify */
	static uint8_t seq_err_count[5] = {0,};
	static uint8_t com_select = 0U;

	/* COM_RX Setting.. */
	if((can_select == CPU1_to_CPU2) || (can_select == CPU2_to_CPU1))
	{
		pkt_size = ATC_TO_ATC_SIZE;	/* ATC -> ATC Size 80 */
		if(Com_Id_Setting_Flag == ATC1_COM_ID)
		{
			com_select = 0U;
		}
		else if(Com_Id_Setting_Flag == ATC2_COM_ID)
		{
			com_select = 1U;
		}
	}
	else if(can_select == ATC_to_ATO)
	{
		pkt_size = ATC_TO_ATO_SIZE;	/* ATC -> ATO Size 80 */
		com_select = 2U;
	}
	else if(can_select == ATO_to_ATC)
	{
		pkt_size = ATO_TO_ATC_SIZE;	/* ATO -> ATC Size 144 */
		com_select = 3U;
	}
	else if(can_select == CPU_to_TEST)
	{
		pkt_size = TEST_TO_CPU_SIZE; /* ATC -> TEST Size 72 */
		com_select = 4U;
	}
	else if(can_select == DEC_to_ATO)
	{
		pkt_size = DEC_TO_ATO_SIZE;	/* DEC -> ATO Size 72 */
		com_select = 5U;
	}
#if 1	// 240618
	else if(can_select == TEST_to_CPU)
	{
		pkt_size = TEST_ATC_TOTAL_PACKET;	/* DEC -> ATO Size 56 */
		com_select = 7U;
	}
#endif
	else if(can_select == Accelerometer)
	{
		pkt_size = ACC_ATO_TOTAL_PACKET;	/* DEC -> ATO Size 56 */
		com_select = 20U;
	}
	can_rx_packet_size = pkt_size;	/* Debugging Packet Size Setting */
	
	/* Sequence Check */
	if(pkt_seq_no[com_select] != verify_data[5])
	{
		PRINTF_ERROR("[CAN_RX_%d] packet seq error : %X, %X\r\n", com_select, pkt_seq_no[com_select], verify_data[5]);
		pkt_seq_no[com_select] = verify_data[5];
		seq_err_count[com_select]++;
		PRINTF_ERROR("[CAN_RX_%d] seq err count : %d\r\n", com_select, seq_err_count[com_select]);
	}
	else
	{
		seq_err_count[com_select] = 0U;
	}
	/* pkt sequence error count 5 error... */
	if(seq_err_count[com_select] == 5)
	{
		pkt_result = CAN_PKT_FAIL;
		seq_err_count[com_select] = 0U;
		PRINTF_ERROR("[CAN_RX_%d] packet fail -> seq error\r\n", can_select);
	}
	pkt_seq_no[com_select] ++;
	pkt_seq_no[com_select] %= CAN_SEQ_NUM;
	
	/* CRC Calculration */
	memcpy(&rcv_crc32, &com_rx_buffer[pkt_size - 4U],4U);
	calc_crc32 = Csin_update_crc(crc32_init_val_csin, verify_data, ((unsigned int) pkt_size) - 4U);

	if(calc_crc32 != rcv_crc32)
	{
		pkt_result = CAN_PKT_FAIL;
		PRINTF_ERROR("[CAN_RX_%d] CRC Fail Rcv -> %08x,  Calc -> %08x\r\n", com_select, rcv_crc32, calc_crc32);
	}
	
	return pkt_result;
}

/*-------------------------------------------------------------------------------------
|  FUNCTIONS  : CAN_Rx_Select
|  BRIEF      : CAN_Rx Data Atc Select Function
|  PARAMETERS : can_rx_data Packet
|  RETURNS    : select_flag(0 : Not Select 1: CPU_TO_CPU  3: ATO_TO_ATC)
|  Notes	  : CAN_RX Select -> Data Type, Source Header, Destination Header
+--------------------------------------------------------------------------------------*/  
uint8_t CAN_Rx_Select(uint8_t *can_data, uint32_t can_id)
{

	uint8_t select_flag = 0U;
	
	static uint8_t atc1_to_can2_rxflag = 0U;	/* ATC#1 -> ATC#2 RX_Buffer Save Set flag */
	static uint8_t atc1_to_ato_rxflag  = 0U;	/* ATC#1 -> ATO   RX_Buffer Save Set flag */
	static uint8_t atc2_to_ato_rxflag  = 0U;	/* ATC#2 -> ATO   RX_Buffer Save Set flag */
	static uint8_t atc2_to_atc1_rxflag = 0U;	/* ATC#2 -> ATC#1 RX_Buffer Save Set flag */
	static uint8_t ato_to_atc1_rxflag  = 0U;	/* ATO   -> ATC#1 RX_Buffer Save Set flag */
#if 1	// 240618
	static uint8_t test_to_cpu_rxflag  = 0U;	/* TEST  -> ATC CPU RX_Buffer Save Set flag */
#endif
	static uint8_t acc_to_cpu_rxflag = 0U;
	uint8_t det_header = 0;
	
	switch(can_id)
	{
		case	CAN_ATC_1_COM_ID	:	/* ATC#1 -> ATC#2 CAN_RX Buffer Create */
										if(Com_Id_Setting_Flag == ATC2_COM_ID)	/* ATC_COM#2 ID */
										{	
											if(atc1_to_can2_rxflag == 0U)
											{
												if((can_data[4] == CPU1_to_CPU2) && (can_data[0] == ATC_COM1_Soc_Header) && (can_data[3] == ATC_COM2_Det_Header))
												{
													atc1_to_can2_rxflag = 1U;	/* Header Data  matching -> CAN_RX Data Copy */
												}
											}
											if(atc1_to_can2_rxflag == 1U)
											{
												memcpy(atc1_to_atc2_data.rxmsg[atc1_to_atc2_data.head].data, can_data, 8);
												atc1_to_atc2_data.head++;
												/* Can Frame Buffer End -> Head Value Clear */
												if(atc1_to_atc2_data.head == CAN_RX_ATC_ATC_END_FRAME)
												{
													atc1_to_atc2_data.head = CAN_RX_START_FRAME;	/* CAN_DATA Head Init */
													atc1_to_can2_rxflag = 0U;
													select_flag = 1U;	/* CAN_RX Device Select */
													PRINTF_CAN_DBG("[CAN_RX] ATC1-> ATC2 Rx Complete\r\n");
												}
											}
										}
										break;
		case	CAN_ATC_2_COM_ID	:
										/* ATC#2 -> ATC#1 CAN_RX Buffer Create */
										if(Com_Id_Setting_Flag == ATC1_COM_ID)	/* ATC_COM#2 ID */
										{
											if(atc2_to_atc1_rxflag == 0U)
											{
												if((can_data[4] == CPU2_to_CPU1) && (can_data[0] == ATC_COM2_Soc_Header) && (can_data[3] == ATC_COM1_Det_Header))
												{
													atc2_to_atc1_rxflag = 1U;
												}
											}
											if(atc2_to_atc1_rxflag == 1U)
											{

												memcpy(atc2_to_atc1_data.rxmsg[atc2_to_atc1_data.head].data, can_data, 8);
												atc2_to_atc1_data.head++;
												if(atc2_to_atc1_data.head == CAN_RX_ATC_ATC_END_FRAME)
												{
													atc2_to_atc1_data.head = CAN_RX_START_FRAME;
													select_flag = 1U;
													atc2_to_atc1_rxflag = 0U;
													PRINTF_CAN_DBG("[CAN_RX] ATC2-> ATC1 Rx Complete\r\n");
												}
											}
										}
										break;
		case	CAN_ATO_COM_ID		:
										/* ATO  ->  ATC#1 CAN_RX Buffer Create */
										if(Com_Id_Setting_Flag == ATC1_COM_ID)
										{
											det_header = ATC_COM1_Det_Header;
										}
										else if(Com_Id_Setting_Flag == ATC2_COM_ID)
										{
											//det_header = ATC_COM2_Det_Header;
											det_header = ATC_COM1_Det_Header;
										}
										
										if(ato_to_atc1_rxflag == 0U)
										{
											if((can_data[4] == ATO_to_ATC) && (can_data[0] == ATO_COM_Soc_Header) && (can_data[3] == det_header))
											{
												ato_to_atc1_rxflag = 1U;
											}
										}
										if(ato_to_atc1_rxflag == 1U)
										{
											memcpy(ato_to_atc_data.rxmsg[ato_to_atc_data.head].data, can_data, 8);
											ato_to_atc_data.head++;
											if(ato_to_atc_data.head == CAN_RX_ATO_ATC_END_FRAME)
											{
												ato_to_atc_data.head = CAN_RX_START_FRAME;
												select_flag = 3U;
												ato_to_atc1_rxflag = 0U;
												PRINTF_CAN_DBG("[CAN_RX] ATO-> ATC Rx Complete\r\n");
											}
										}
										break;
		case	CAN_ATC_COM_ID		:
										if(Com_Id_Setting_Flag == ATO_COM_ID) /* ATC_ATO ID */
										{
											if(atc1_to_ato_rxflag == 0U)
											{
												if((can_data[4] == ATC_to_ATO) && ((can_data[0] == ATC_COM1_Soc_Header) 
												|| (can_data[0] == ATC_COM2_Soc_Header)) && (can_data[3] == ATO_COM_Det_Header))
												{
													atc1_to_ato_rxflag = 1U;
												}
											}
											if(atc1_to_ato_rxflag == 1U)
											{
												memcpy(atc1_to_ato_data.rxmsg[atc1_to_ato_data.head].data, can_data, 8);
												atc1_to_ato_data.head++;
												if(atc1_to_ato_data.head == CAN_RX_ATC_ATO_END_FRAME)
												{
													atc1_to_ato_data.head = CAN_RX_START_FRAME;
													select_flag = 2U;
													atc1_to_ato_rxflag = 0U;
													PRINTF_CAN_DBG("[CAN_RX] ATC1-> ATO Rx Complete\r\n");
												}
											}
										}
										break;
#if 1	//240618
		case	CAN_TEST_COM_ID		:
										/* TEST -> ATC CPU CAN_RX Buffer Create */
										if(Com_Id_Setting_Flag == ATC1_COM_ID)
										{
											det_header = ATC_COM1_Det_Header;
										}
										else if(Com_Id_Setting_Flag == ATC2_COM_ID)
										{
											det_header = ATC_COM2_Det_Header;
										}
										
										if(test_to_cpu_rxflag == 0U)
										{
											if((can_data[4] == TEST_to_CPU) && (can_data[0] == TEST_Soc_Header) && (can_data[3] == det_header))
											{
												test_to_cpu_rxflag = 1U;
											}
										}
										if(test_to_cpu_rxflag == 1U)
										{

											memcpy(test_to_cpu_data.rxmsg[test_to_cpu_data.head].data, can_data, 8);
											test_to_cpu_data.head++;
											if(test_to_cpu_data.head == TEST_ATC_RCV_PACKET)
											{
												test_to_cpu_data.head = CAN_RX_START_FRAME;
												select_flag = 7U;
												test_to_cpu_rxflag = 0U;
												PRINTF_CAN_DBG("[CAN_RX] TEST-> ATC CPU Rx Complete\r\n");
											}
										}
										break;
#endif
		case	CAN_ACC_COM_ID		:
										/* ACC -> ATC CPU CAN_RX Buffer Create */
										if(acc_to_cpu_rxflag == 0U)
										{
											if((can_data[4] == Accelerometer) && (can_data[0] == ATC_COM1_Soc_Header) && (can_data[3] == ATO_COM_Det_Header))
											{
												acc_to_cpu_rxflag = 1U;
											}
										}
										if(acc_to_cpu_rxflag == 1U)
										{

											memcpy(acc_to_cpu_data.rxmsg[acc_to_cpu_data.head].data, can_data, 8);
											acc_to_cpu_data.head++;
											if(acc_to_cpu_data.head == ACC_ATO_RCV_PACKET)
											{
												acc_to_cpu_data.head = CAN_RX_START_FRAME;
												select_flag = 20U;
												acc_to_cpu_rxflag = 0U;
												PRINTF_CAN_DBG("[CAN_RX] ACC-> ATO CPU Rx Complete\r\n");
											}
										}
										break;
		default :
										break;
	}

	return select_flag;
}
/*-------------------------------------------------------------------------------------
|  FUNCTIONS  : CAN_Rx_Ato_Select
|  BRIEF      : CAN_Rx Data Ato Select Function
|  PARAMETERS : can_rx_data Packet
|  RETURNS    : select_flag(0 : Not Select 2: ATO_TO_ATC_#1  12: DEC_TO_ATO)
+--------------------------------------------------------------------------------------*/ 
uint8_t CAN_Rx_Ato_Select(uint8_t *can_data, uint32_t can_id)
{

	uint8_t select_flag = 0U;
	static uint8_t dec_to_ato_rxflag = 0U;

	switch (can_id)
	{
		case	CAN_DEC_COM_ID   :
									/* DEC -> ATO CAN_RX Buffer Create */
									if(dec_to_ato_rxflag == 0U)
									{
										if((can_data[4] == DEC_to_ATO) && (can_data[0] == DEC_Soc_Header) && (can_data[3] == ATO_COM_Soc_Header))
										{
											dec_to_ato_rxflag = 1U;
										}
									}
									if(dec_to_ato_rxflag == 1U)
									{
								 		memcpy(dec_to_ato_data.rxmsg[dec_to_ato_data.head].data, &can_data[0], 8);
										dec_to_ato_data.head++;
										if(dec_to_ato_data.head == CAN_RX_DEC_ATO_END_FRAME)
										{
											dec_to_ato_data.head = CAN_RX_START_FRAME;
											select_flag = 12U;
											dec_to_ato_rxflag = 0U;
											PRINTF_CAN_DBG("[CAN2_RX] DEC-> ATO Rx Complete\r\n");
										}
									}
									break;
		default :
									break;
	}

	return select_flag;
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_Pkt_Save
|  BRIEF      : CAN_Rx DAta Select OK -> CAN_RX Data Packet Save Function
|  PARAMETERS : hd(CAN_RX Buffer)
|				can_select(CAN_RX Buffer Select Flag)
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void CAN_Pkt_Save(uint8_t can_select, uint32_t can_id)
{	
	
	uint8_t	can_rx_complete = 0;

	can_rx_complete = CAN_Rx_Buf_Proc(can_select, can_id);	/* CAN Select ->  Data Buf SPI TX Msg Put */

	if(can_rx_complete == CAN_RX_COMPLETE)
	{
		PRINTF_CAN_DBG("[CAN_RX] Complete Time -> %d\r\n", osKernelGetTickCount());
		PRINTF_CAN_DBG("[CH_%d] -> ",(can_select == DEC_to_ATO) ? 2 : 1);
		if ((com_flag & COM_FLAG_CAN_RX) == COM_FLAG_CAN_RX)
		{
			HEXA_View_new((uint8_t *)"[CAN_RX] RECEIVE_DATA", (uint8_t *)com_rx_buffer, can_rx_packet_size,8);
		}
	}
	else
	{
		if ((dbg_flag & DBG_FLAG_DEBUG_ERR) == DBG_FLAG_DEBUG_ERR)
		{
			HEXA_View_new((uint8_t *)"[CAN_RX] ERROR", (uint8_t *)com_rx_buffer, can_rx_packet_size,8);
		}
	}
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_Rx_Buf_Proc
|  BRIEF      : CAN_RX Buffer Control Function
|  PARAMETERS : data
|				can_select(CAN_RX Buffer Select Flag)
|  RETURNS    : None
+----------------------------------------------------------------------------*/
uint8_t CAN_Rx_Buf_Proc(uint8_t can_select, uint32_t can_id)
{

	uint8_t   offset = 0x00;
	uint8_t   offset_pos = 0;
	uint8_t   rx_complete = 0;	/* Can_Rx Complete Create */
	uint8_t   rx_idx = 0;		/* CAN_RX Packet For index */
	uint8_t	  pkt_result = 0;	/* CAN_RX Packet Data Verification Result Create*/
	
	memset(&com_rx_buffer, 0, 256);	/* CAN_RX Buffer 0 Setting */
	
	/* Can Rx Data */
	if((can_select == CPU1_to_CPU2) || (can_select == CPU2_to_CPU1))	/* ATC -> ATC Can Data */
	{
		if(can_id == CAN_ATC_1_COM_ID)
		{
			/* CAN Frame Memory Copy.. */
			for(rx_idx = CAN_RX_START_FRAME; rx_idx< CAN_RX_ATC_ATC_END_FRAME; rx_idx++)
			{
				offset_pos = (offset * 8U);
				memcpy(&com_rx_buffer[offset_pos], atc1_to_atc2_data.rxmsg[rx_idx].data, 8);
				offset++;
			}
		}
		else if(can_id == CAN_ATC_2_COM_ID)
		{
			/* CAN Frame Memory Copy.. */
			for(rx_idx = CAN_RX_START_FRAME; rx_idx< CAN_RX_ATC_ATC_END_FRAME; rx_idx++)
			{
				offset_pos = (offset * 8U);
				memcpy(&com_rx_buffer[offset_pos], atc2_to_atc1_data.rxmsg[rx_idx].data, 8);
				offset++;
			}
		}
		
	}
	else if(can_select == ATC_to_ATO) /* ATC -> ATO Can Data */
	{
		//if(can_id == CAN_ATC_1_COM_ID)
		if(can_id == CAN_ATC_COM_ID)
		{
			for(rx_idx = CAN_RX_START_FRAME; rx_idx< CAN_RX_ATC_ATO_END_FRAME; rx_idx++)
			{
				offset_pos = (offset * 8U);
				memcpy(&com_rx_buffer[offset_pos], atc1_to_ato_data.rxmsg[rx_idx].data, 8);
				offset++;
			}
		}
		else if(can_id == CAN_ATC_2_COM_ID)
		{
			for(rx_idx = CAN_RX_START_FRAME; rx_idx< CAN_RX_ATC_ATO_END_FRAME; rx_idx++)
			{
				offset_pos = (offset * 8U);
				memcpy(&com_rx_buffer[offset_pos], atc2_to_ato_data.rxmsg[rx_idx].data, 8);
				offset++;
			}
		}
	}
	else if(can_select == ATO_to_ATC) /* ATO -> ATC Can Data */
	{
		for(rx_idx = CAN_RX_START_FRAME; rx_idx< CAN_RX_ATO_ATC_END_FRAME; rx_idx++)
		{
			offset_pos = (offset * 8U);
			memcpy(&com_rx_buffer[offset_pos], ato_to_atc_data.rxmsg[rx_idx].data, 8);
			offset++;
		}
	}
	else if(can_select == DEC_to_ATO)	/* DEC -> ATO Can Data */
	{
		for(rx_idx = CAN_RX_START_FRAME; rx_idx< CAN_RX_DEC_ATO_END_FRAME; rx_idx++)
		{
			offset_pos = (offset * 8U);
			memcpy(&com_rx_buffer[offset_pos], dec_to_ato_data.rxmsg[rx_idx].data, 8);
			offset++;
		}
	}
#if 1	// 240618
	else if(can_select == TEST_to_CPU)	/* DEC -> ATO Can Data */
	{
		for(rx_idx = CAN_RX_START_FRAME; rx_idx < 7U; rx_idx++)
		{
			offset_pos = (offset * 8U);
			memcpy(&com_rx_buffer[offset_pos], test_to_cpu_data.rxmsg[rx_idx].data, 8);
			offset++;
		}
	}
#endif
	else if(can_select == Accelerometer)	/* DEC -> ATO Can Data */
	{
		for(rx_idx = CAN_RX_START_FRAME; rx_idx < 5U; rx_idx++)
		{
			offset_pos = (offset * 8U);
			memcpy(&com_rx_buffer[offset_pos], acc_to_cpu_data.rxmsg[rx_idx].data, 8);
			offset++;
		}
	}
	
	pkt_result = CAN_PktVerify(com_rx_buffer, can_select);	/* CAN RX Packet ???? -> Size, Crc */
	
	if(pkt_result != CAN_PKT_FAIL)	/* Can_Rx Packet Success Ok -> Msg Queue PUT.. */
	{
		/* ATO_MEM CAN_RX Complete -> ATO_CPU SPI_TX */
		if(can_select == Accelerometer)
		{
			Acc_To_Spi_Msg_Put(&com_rx_buffer[13U]);
		}
		else
		{
			Can_To_Spi_Msg_Put(com_rx_buffer); /* CAN_RX Buffer -> SPI TX Buffer Msg Put */
		}
		
		rx_complete = 1U;
		
		if(can_select == DEC_to_ATO)
		{
			HAL_GPIO_TogglePin(CAN2_RX_LED_GPIO_Port, CAN2_RX_LED_Pin);
		}
		else
		{
			HAL_GPIO_TogglePin(CAN1_RX_LED_GPIO_Port, CAN1_RX_LED_Pin);
		}
	}
	else
	{
		PRINTF_ERROR("[CAN_RX] Packet Verify Fail\r\n");
	}

	return rx_complete; /* RX buffer complete ?? */
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_RX_Save
|  BRIEF      : Saves received CAN data in the receive buffer
|  PARAMETERS : can    : CAN Channel
|				id	   : CAN ID
|				rxdata : Pointer to received CAN Rx message structure
|  RETURNS    : None
+----------------------------------------------------------------------------*/  
void CAN_RX_Save(uint8_t can, uint32_t id, uint8_t* rxdata)
{

	CAN_RX_BUFFER *queue;

	/* CAN Channel Select */
	if (can == (uint8_t)FE_CAN_1)
	{
		queue = &CAN1_Rx_Buffer;
	}
	else
	{
		queue = &CAN2_Rx_Buffer;
	}
		
	/* RX Queue Buffer Full Check */
	if (CAN_RX_Full(can) != 1U)
	{
		queue->rxmsg[queue->tail].id = id; /* Save CAN ID */
		memcpy(&(queue->rxmsg[queue->tail].data), rxdata, CAN_DATA_SIZE); /* Save CAN data 8Byte */
		queue->tail = (uint16_t)CAN_RX_Next((queue->tail));
	}
	else
	{
		/* RX Queue Buffer Full Debug Message Display */
		mprintf("[CAN_RX] FULL\r\n");
	}
	
	return;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_RX_Full
|  BRIEF      : Checks if the receive buffer is full
|  PARAMETERS : can    : CAN Channel
|				id	   : CAN ID
|				rxdata : Pointer to received CAN Rx message structure
|  RETURNS    : 0: Not full, 1: Full
+----------------------------------------------------------------------------*/   
uint8_t CAN_RX_Full(uint8_t can)
{	
	CAN_RX_BUFFER *queue;
	
	uint8_t full = 0;

	/* CAN Channel Select */
	if (can == (uint8_t)FE_CAN_1)
	{
		queue = &CAN1_Rx_Buffer;
	}
	else
	{
		queue = &CAN2_Rx_Buffer;
	}

	/* RX Queue Buffer Full Check */
	if (CAN_RX_Next((queue->tail)) == queue->head)
	{
		full = 1;
	}

	return full;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_RX_Load
|  BRIEF      : Loads CAN data from the receive buffer
|  PARAMETERS : can    : CAN Channel
|				id	   : CAN ID
|				rxdata : Pointer to received CAN Rx message structure
|  RETURNS    : None
+----------------------------------------------------------------------------*/   
void CAN_RX_Load(uint8_t can, uint32_t* id, uint8_t* rxdata)
{
	CAN_RX_BUFFER *queue;

	/* CAN Channel Select */
	if (can == (uint8_t)FE_CAN_1)
	{
		queue = &CAN1_Rx_Buffer;
	}
	else
	{
		queue = &CAN2_Rx_Buffer;
	}

	/* RX Queue Buffer Empty Check */
	if (CAN_RX_Empty(can) != 1U)
	{
		*id = queue->rxmsg[queue->head].id; /* Load CAN ID */
		memcpy(rxdata, &(queue->rxmsg[queue->head].data), CAN_DATA_SIZE); /* Load data CAN 8Byte */
		queue->head = (uint16_t)CAN_RX_Next((queue->head));
	}
	else
	{
		/* RX Queue Buffer Empty Debug Message Display */
		mprintf("CAN RX EMPTY\r\n");
	}

	return;
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : CAN_RX_Empty
|  BRIEF      : CAN_RX Empty Check Function
|  PARAMETERS : can 	:CAN Channel
|  RETURNS    : 0 -> Not Empty,	1 -> Empty
+----------------------------------------------------------------------------*/     
uint8_t CAN_RX_Empty(uint8_t can)
{
	CAN_RX_BUFFER *queue;
	uint8_t empty = 0;

	/* CAN Channel Select */
	if (can == (uint8_t)FE_CAN_1)
	{
		queue = &CAN1_Rx_Buffer;
	}
	else
	{
		queue = &CAN2_Rx_Buffer;
	}
	
	/* RX Queue Buffer Empty Check */
	if (queue->tail == queue->head)
	{
		empty = 1;
	}

	return empty;
}
/*----------------------------------------------------------
|  FUNCTIONS  : Can_Tx_Debug_Proc
|  BRIEF      : Can_Tx Debugging Logic
|  PARAMETERS : type -> CPU CAN_TX Location
|  RETURNS    : None
|  MEMO		  : 
+------------------------------------------------------------*/
void Can_Tx_Debug_Proc(uint8_t type)
{
	if(type == CPU1_to_CPU2)
	{
		HEXA_View_new((uint8_t *)"[CAN_TX] ATC1->ATC2 SEND_DATA", (uint8_t *)&ATC_COM_1_2_TxBuf, sizeof(typeCAN_ATC1_2), 8);
	}
	else if(type == CPU2_to_CPU1)
	{
		HEXA_View_new((uint8_t *)"[CAN_TX] ATC2->ATC1 SEND_DATA", (uint8_t *)&ATC_COM_1_2_TxBuf, sizeof(typeCAN_ATC1_2), 8);
	}
	else if(type == ATC_to_ATO)
	{
		HEXA_View_new((uint8_t *)"[CAN_TX] ATC->ATO SEND_DATA", (uint8_t *)&ATC_To_ATO_TxBuf, sizeof(typeCAN_ATC_TO_ATO), 8);
	}
	else if(type == ATO_to_ATC)
	{
		HEXA_View_new((uint8_t *)"[CAN_TX] ATO->ATC SEND_DATA", (uint8_t *)&ATO_To_ATC_TxBuf, sizeof(typeCAN_ATO_TO_ATC), 8);
	}
	else if(type == CPU_to_TEST)
	{
		HEXA_View_new((uint8_t *)"[CAN_TX] ATC->TEST SEND_DATA", (uint8_t *)&ATC_To_TEST_TxBuf, sizeof(typeCAN_ATC_TO_TEST), 8);
	}
	else if(type == Accelerometer)
	{
		HEXA_View_new((uint8_t *)"[CAN_TX] ACC->ATO SEND_DATA", (uint8_t *)&ACC_To_ATO_TxBuf, sizeof(typeCAN_ACC), 8);
	}
}

void CAN_SendData_break_cnt_set(uint32_t value)
{
	break_cnt_max = value;
	mprintf("break cnt max value set : %d\r\n", break_cnt_max);
}

void CAN_ReInit(CAN_HandleTypeDef *hcan)
{
	if (HAL_CAN_DeInit(hcan) != HAL_OK)
	{
		Error_Handler();
	}
	osDelay(1U);
	if (HAL_CAN_Init(hcan) != HAL_OK)
	{
		Error_Handler();
	}
}

/* USER CODE END 1 */
