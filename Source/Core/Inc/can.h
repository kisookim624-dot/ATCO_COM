/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    can.h
  * @brief   This file contains all the function prototypes for
  *          the can.c file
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
#ifndef __CAN_H__
#define __CAN_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
#include "usart.h"
#include "msg.h"
#include "rbuff.h"
/* USER CODE END Includes */

extern CAN_HandleTypeDef hcan1;

extern CAN_HandleTypeDef hcan2;

/* USER CODE BEGIN Private defines */
extern osThreadId_t can1_txHandle;
extern osThreadId_t can1_rxHandle;
extern osThreadId_t dec_can_txHandle;
extern osThreadId_t can2_rxHandle;

/* CAN_TX OR CAN_RX Channel Setting */
#define CAN_CH1 0
#define CAN_CH2 1

/* CAN1_RX COM_ID */
#define CAN_ATC_1_COM_ID		0x400	// ATC1 to ATC2
#define CAN_ATC_2_COM_ID		0x410	// ATC2 to ATC1
#define CAN_ATC_COM_ID			0x420	// ATC to ATO
#define CAN_ATO_COM_ID			0x100	// ATO to ATC
#define CAN_TEST_COM_ID			0x200
#define CAN_ACC_COM_ID			0x500

/* CAN2_RX COM_ID */
#define CAN_DEC_COM_ID			0x300

/* CAN1_TX Data Total Packet */
#define ATC1_2_TOTAL_PACKET 	10U
#define ATC_ATO_TOTAL_PACKET 	8U
#define ATC_TEST_TOTAL_PACKET 	6U
#define ATO_ATC_TOTAL_PACKET 	20U


#define TEST_ATC_RCV_PACKET		7U
#define TEST_ATC_TOTAL_PACKET   56U

#define ACC_ATO_RCV_PACKET		5U
#define ACC_ATO_TOTAL_PACKET    40U

/* CAN2_TX Data Total Packet */
#define DEC_ATO_TOTAL_PACKET	9U
#define ATO_DEC_TOTAL_PACKET	6U
#define ACC_TOTAL_PACKET		5U

/* CAN_RX Frame Defines */
#define CAN_RX_START_FRAME			0
#define CAN_RX_ATC_ATC_END_FRAME	(ATC1_2_TOTAL_PACKET)
#define CAN_RX_ATC_ATO_END_FRAME	(ATC_ATO_TOTAL_PACKET)
#define CAN_RX_ATO_ATC_END_FRAME	(ATO_ATC_TOTAL_PACKET)
#define CAN_RX_TEST_ATC_END_FRAME	(ATC_TEST_TOTAL_PACKET)
#define CAN_RX_DEC_ATO_END_FRAME	(DEC_ATO_TOTAL_PACKET)
#define CAN_RX_ATO_DEC_END_FRAME	(ATO_DEC_TOTAL_PACKET)

/* DATA SIZE Definition */
#define ATC_TO_ATC_SIZE		(CAN_RX_ATC_ATC_END_FRAME  * 8)
#define ATC_TO_ATO_SIZE		(CAN_RX_ATC_ATO_END_FRAME  * 8)
#define ATO_TO_ATC_SIZE		(CAN_RX_ATO_ATC_END_FRAME  * 8)
#define ATO_TO_DEC_SIZE		(CAN_RX_ATO_DEC_END_FRAME  * 8)
#define DEC_TO_ATO_SIZE		(CAN_RX_DEC_ATO_END_FRAME  * 8)
#define TEST_TO_CPU_SIZE	(CAN_RX_TEST_ATC_END_FRAME * 8)

/* CAN_TX Source Header Code */
#define ATC_COM1_Soc_Header		(0x40)
#define ATC_COM2_Soc_Header		(0x41)
#define ATO_COM_Soc_Header		(0x10)
#define DEC_Soc_Header			(0x30)
#if 1	// 240618
#define TEST_Soc_Header			(0x20)
#endif

/* CAN_TX Destination Header Code */
#define ATC_COM1_Det_Header		(0x40)
#define ATC_COM2_Det_Header		(0x41)
#define ATO_COM_Det_Header		(0x10)
#define DEC_Det_Header			(0x30)

/* Can_Tx Sequence */
#define CAN_SEQ_NUM	256
/* COM_DATA_TYPE Definition */
#define COM_DATA_TYPE	4

/* CAN_Define Etc */
#define CAN_RX_COMPLETE 		1U
#define	CAN_MAX_SIZE			8
#define	FE_CAN_1				((uint8_t)0x01U)
#define	FE_CAN_2				((uint8_t)0x02U)
#define CAN_RX_MAX				((uint8_t)(128U))
#define CAN_RX_Next(index) 		(((index) + 1U) % (uint8_t)CAN_RX_MAX)
#define CAN_DATA_SIZE   		((uint8_t)8U)

/* CAN_PACKET DEFINITION */
#define	CAN_PKT_SUCCESS	1U
#define CAN_PKT_FAIL	0U

/* CAN_Frame1 Data */
typedef struct{
	uint8_t	com_header1;
	uint8_t	total_packet;
	uint8_t	current_packet1;
	uint8_t	destination_header1;
	uint8_t	data_type;
	uint8_t	seq_num;
	uint8_t	destination_bd;
	uint8_t	dummy_data_size;
}Can_Tx_Frame;

/* SPI -> CAN Data Format */
typedef struct{
	uint8_t spi_rx_data[8]; /* SPI_RX Data */
}Can_Tx_Data_Fromat;

/* CAN_Frame Last Data */
typedef struct{
	uint8_t	  com_header10;
	uint8_t	  total_packet2;
	uint8_t	  current_packet10;
	uint8_t	  destiantion_header10;
	uint32_t  crc32val;
}Can_Tx_Last_Frame;

/* ATC -> ATC Type Definition */
typedef struct typeCAN_ATC1_2_tag
{
	/* frame 1 */
	Can_Tx_Frame	frame1;
	/* frame 2 ~ 9  -> SPI_RX Data Packet */
	//Can_Tx_Data_Fromat	frame_data[8];
	Can_Tx_Data_Fromat	frame_data[ATC1_2_TOTAL_PACKET-2U];
	/* frame 10 */
	Can_Tx_Last_Frame	frame_last;
}typeCAN_ATC1_2;
/* ATC -> ATO Type Definition */
typedef struct typeCAN_ATC_TO_ATO_tag
{
	/* frame 1 */
	Can_Tx_Frame	frame1;
	/* frame 2 ~ 7  -> SPI_RX Data Packet */
	//Can_Tx_Data_Fromat	frame_data[6];
	Can_Tx_Data_Fromat	frame_data[ATC_ATO_TOTAL_PACKET-2U];
	/* frame 8 */
	Can_Tx_Last_Frame	frame_last;
}typeCAN_ATC_TO_ATO;

/* ATO -> ATC Type Definition */
typedef struct typeCAN_ATO_TO_ATC_tag
{
	/* frame 1 */
	Can_Tx_Frame	frame1;
	/* frame 2 ~ 16  -> SPI_RX Data Packet */
	//Can_Tx_Data_Fromat	frame_data[7];
	Can_Tx_Data_Fromat	frame_data[ATO_ATC_TOTAL_PACKET-2U];
	/* frame 17 */
	Can_Tx_Last_Frame	frame_last;
}typeCAN_ATO_TO_ATC;

/* ATO -> ATC Type Definition */
typedef struct typeCAN_ATC_TO_TEST_tag
{
	/* frame 1 */
	Can_Tx_Frame	frame1;
	/* frame 2 ~ 6  -> SPI_RX Data Packet */
	Can_Tx_Data_Fromat	frame_data[4];
	/* frame 7 */
	Can_Tx_Last_Frame	frame_last;
}typeCAN_ATC_TO_TEST;

/* DEC -> ATO Type Definition */
typedef struct typeCAN_ATO_TO_DEC_tag
{
	/* frame 1 */
	Can_Tx_Frame	frame1;
	/* frame 2 ~  -> SPI_RX Data Packet */
	//Can_Tx_Data_Fromat	frame_data[7];
	Can_Tx_Data_Fromat	frame_data[ATO_DEC_TOTAL_PACKET-2U];
	/* frame Last */
	Can_Tx_Last_Frame	frame_last;
}typeCAN_ATO_TO_DEC;

typedef struct typeCAN_DEC_TO_ATO_tag
{
	/* frame 1 */
	Can_Tx_Frame	frame1;
	/* frame 2 ~  -> SPI_RX Data Packet */
	//Can_Tx_Data_Fromat	frame_data[7];
	Can_Tx_Data_Fromat	frame_data[DEC_ATO_TOTAL_PACKET-2U];
	/* frame Last */
	Can_Tx_Last_Frame	frame_last;
}typeCAN_DEC_TO_ATO;

typedef struct typeCAN_ACC_tag
{
	/* frame 1 */
	Can_Tx_Frame	frame1;
	/* frame 2 ~  -> SPI_RX Data Packet */
	//Can_Tx_Data_Fromat	frame_data[7];
	Can_Tx_Data_Fromat	frame_data[3];
	/* frame Last */
	Can_Tx_Last_Frame	frame_last;
}typeCAN_ACC;


typedef struct
{
	uint32_t id;
	uint8_t  data[8];
} CAN_RX_MSG;

typedef struct
{
	CAN_RX_MSG rxmsg[CAN_RX_MAX];
	uint16_t head;
	uint16_t tail;
} CAN_RX_BUFFER;

typedef struct
{
	uint8_t	source_header;
	uint8_t	total_packet;
	uint8_t	current_packet;
	uint8_t	destination_header;
	uint8_t	data_type;
	uint8_t	seq;
	uint8_t	destination_board;
	uint8_t	dummy_data_size; 
} CAN_Header;

typedef struct
{
	uint8_t	source_header;
	uint8_t	total_packet;
	uint8_t	current_packet;
	uint8_t	destination_header;
	uint32_t crc;
} CAN_Trailer;

extern osEventFlagsId_t CAN_Rx_EventHandle;
extern osMutexId_t Can_MutexHandle;

/* USER CODE END Private defines */

void MX_CAN1_Init(void);
void MX_CAN2_Init(void);

/* USER CODE BEGIN Prototypes */
extern void can1_tx_proc(void);
extern void can1_rx_proc(void);
extern void dec_can_tx_proc(void);
extern void can2_rx_proc(void);
extern void CanBus_RxInit(void);
extern uint8_t CAN_RX_Full(uint8_t can);
extern uint8_t CAN_RX_Empty(uint8_t can);
extern void CAN_RX_Save(uint8_t can, uint32_t id, uint8_t* rxdata);
extern void CAN_RX_Load(uint8_t can, uint32_t* id, uint8_t* rxdata);
extern void CAN_SendData_break_cnt_set(uint32_t value);

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __CAN_H__ */

