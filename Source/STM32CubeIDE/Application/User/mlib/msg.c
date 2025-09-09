/*
 * msg.c
 *
 *  Created on: Nov 29, 2022
 *      Author: JW.K
 */
#include "cmsis_os2.h"
#include "msg.h"
#include "rbuff.h"
#include "spi.h"
#include "app_acc.h"
// for define ACC_ADD
#include "main.h"

rbuf_t can_to_spi_data;
rbuf_t tcms_to_spi_data;
rbuf_t dgns_to_spi_data;
rbuf_t acc_data;
#if (ACC_ADD)
rbuf_t acc_to_spi_data;
#endif

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Spi_To_Can_MSG_Put
|  BRIEF      : Packets received through SPI communication
|               are delivered to the CAN buffer.
|  PARAMETERS : SPI data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Spi_To_Can_MSG_Put(uint8_t *msg_data)
{
	osMessageQueuePut(can_MsgQueueHandle, msg_data, 0U, 0U);
	//osThreadYield();
}

#if 1
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Spi_To_Can_Dec_MSG_Put
|  BRIEF      : Packets received through SPI communication
|               are delivered to the CAN buffer.
|  PARAMETERS : SPI data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Spi_To_Can_Dec_MSG_Put(uint8_t *msg_data)
{
	osMessageQueuePut(can_dec_MsgQueueHandle, msg_data, 0U, 0U);
	//osThreadYield();
}
#endif

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Spi_To_Eth_MSG_Put
|  BRIEF      : Packets received through SPI communication
|               are delivered to the Ethernet buffer.
|  PARAMETERS : SPI data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Spi_To_Tcms_MSG_Put(uint8_t *msg_data)
{
	osMessageQueuePut(tcms_MsgQueueHandle, msg_data, 0U, 0U);
	//osThreadYield();
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Spi_To_Dgns_Msg_Put
|  BRIEF      : Packets received through SPI communication
|               are delivered to the Ethernet buffer.
|  PARAMETERS : SPI data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Spi_To_Dgns_Msg_Put(uint8_t *msg_data)
{
	osMessageQueuePut(dgns_MsgQueueHandle, msg_data, 0U, 0U);
}
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Can_To_Spi_Msg_Put
|  BRIEF      : Packets received through CAN communication
|               are delivered to the SPI buffer.
|  PARAMETERS : CAN data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Can_To_Spi_Msg_Put(uint8_t *msg_data)
{
	rbuf_put(&can_to_spi_data, msg_data, *(uint16_t *)msg_data);
	//osMessageQueuePut(spi_canMsgQueueHandle, msg_data, 0U, 0U);
	osEventFlagsSet(spi_tx_evtHandle, SPI_TX_EVT_CAN_MSG);
	//osThreadYield();
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Tcms_To_Spi_Msg_Put
|  BRIEF      : Packets received through Ethernet communication
|               are delivered to the SPI buffer.
|  PARAMETERS : Ethernet Tcms data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Tcms_To_Spi_Msg_Put(uint8_t *msg_data)
{
	rbuf_put(&tcms_to_spi_data, msg_data, 64);
	//osMessageQueuePut(spi_ethMsgQueueHandle, msg_data, 0U, 0U);
	osEventFlagsSet(spi_tx_evtHandle, SPI_TX_EVT_TCMS_MSG);
	//osThreadYield();
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Dgns_To_Spi_Msg_Put
|  BRIEF      : Packets received through Ethernet communication
|               are delivered to the SPI buffer.
|  PARAMETERS : Ethernet Dgns data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Dgns_To_Spi_Msg_Put(uint8_t *msg_data)
{
	rbuf_put(&dgns_to_spi_data, msg_data, 12);
	osEventFlagsSet(spi_tx_evtHandle, SPI_TX_EVT_DGNS_MSG);
}

#if (ACC_ADD)
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Acc_Msg_Put
|  BRIEF      : Packets received through RS-485 communication
|               are delivered to the SPI buffer.
|  PARAMETERS : RS-485 data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Acc_Msg_Put(uint8_t *msg_data)
{
	rbuf_put(&acc_data, msg_data, 7);
	//osMessageQueuePut(spi_ethMsgQueueHandle, msg_data, 0U, 0U);
	osEventFlagsSet(uart6_evtHandle, ACC_RX_EVT);
	//osThreadYield();
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Acc_Msg_Put
|  BRIEF      : Packets received through RS-485 communication
|               are delivered to the SPI buffer.
|  PARAMETERS : RS-485 data
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Acc_To_Spi_Msg_Put(uint8_t *msg_data)
{
	rbuf_put(&acc_to_spi_data, msg_data, 4);
	osEventFlagsSet(spi_tx_evtHandle, SPI_TX_EVT_ACC_MSG);
}
#endif
