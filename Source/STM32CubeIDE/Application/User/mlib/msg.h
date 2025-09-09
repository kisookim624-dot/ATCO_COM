/*
 * msg.h
 *
 *  Created on: Nov 29, 2022
 *      Author: user
 */
#include "cmsis_os2.h"
// for define ACC_ADD
#include "main.h"

#ifndef APPLICATION_USER_MLIB_MSG_H_
#define APPLICATION_USER_MLIB_MSG_H_
//#define MSGQUEUE_OBJECTS 16                     // number of Message Queue Objects
#define MSGQUEUE_OBJECTS 4                     // number of Message Queue Objects

typedef struct {                                // object data type
  uint8_t Buf[32];
  uint16_t Idx;
} MSGQUEUE_OBJ_t;

typedef struct{
	uint16_t data_size;
	uint8_t seq_num;
	uint8_t board_req;
	uint8_t data_type;
	uint8_t loc_information;
	uint8_t buf[30];
	uint32_t crc32val;	
} SPI_TO_CAN_MSG;

extern osMessageQueueId_t can_MsgQueueHandle;
extern osMessageQueueId_t can_dec_MsgQueueHandle;
extern osMessageQueueId_t tcms_MsgQueueHandle;
extern osMessageQueueId_t dgns_MsgQueueHandle;

extern osMessageQueueId_t spi_canMsgQueueHandle;
extern osMessageQueueId_t spi_ethMsgQueueHandle;
extern osEventFlagsId_t spi_tx_evtHandle;
extern osEventFlagsId_t uart6_evtHandle;

extern void Spi_To_Can_MSG_Put(uint8_t *msg_data);
extern void Spi_To_Can_Dec_MSG_Put(uint8_t *msg_data);
extern void Spi_To_Tcms_MSG_Put(uint8_t *msg_data);
extern void Spi_To_Dgns_Msg_Put(uint8_t *msg_data);
extern void Can_To_Spi_Msg_Put(uint8_t *msg_data);;
extern void Tcms_To_Spi_Msg_Put(uint8_t *msg_data);
extern void Dgns_To_Spi_Msg_Put(uint8_t *msg_data);
extern void Acc_Msg_Put(uint8_t *msg_data);
#if (ACC_ADD)
extern void Acc_To_Spi_Msg_Put(uint8_t *msg_data);
#endif

#endif /* APPLICATION_USER_MLIB_MSG_H_ */
