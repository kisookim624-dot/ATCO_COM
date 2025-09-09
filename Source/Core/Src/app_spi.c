/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_spi.c
  * @brief   This file provides functions for SPI application.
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
#include "cmsis_os.h"
#include "cmsis_os2.h"

#include "rbuff.h"
#include "msg.h"

#include "main.h"
#include "usart.h"
#include "spi.h"
#include "MemLib.h"
#include "board.h"
#include "app_spi.h"
#include "crc.h"
#include "ethernet.h"
#include "UsrCmdlnp.h"
#include "Board_Config.h"


/* Private defines -----------------------------------------------------------*/
/* Common define */
#define SEQ_MIN				0U
#define SEQ_MAX				255U
#define CRC_SIZE			4U
#define MSGQUEUE_TIMEOUT	3U
/* Common define END */

/* CAN Interface */
#define CAN_TOTAL_NUM		1U		// Total number of CAN communication packets
#define CAN_DATA_TYPE		4U		// Data type of CAN communication
#define CAN_DESTINATION		6U		// Target board of CAN communication
#define CAN_SPI_DATA_LOC	8U		// SPI data location received through CAN communication
#define CAN_DUMMY_SIZE		7U		// Dummy size of data in CAN communication packet
/* CAN Interface END */

/* Ethernet Interface */
#define	TCMS_PACKET_SIZE	64U		// Total number of TCMS Ethernet communication packets
#define DGNS_PACKET_SIZE	12U		// Total number of DGNS Ethernet communication packets
/* Ethernet Interface END */

/* SPI Interface */
#define SPI_HEADER_SIZE		4U		// Packet header size for CPU transmit
#define SPI_TRAILER_SIZE	8U		// Packet trailer size for CPU transmit
#define SIZE_INFO_BYTE		2U		// Used to calculate Packet size excluding Data Size bytes
#define SPI_FRAME_SIZE		14U		// (HEADER_SIZE) + (TRAILER_SIZE) + (CRC_SIZE) - (SIZE_INFO_BYTE), real size : 16byte
#define SPI_SEQ_LOC			2U		// Sequence location in SPI packet
#define SPI_DATA_TYPE_LOC	4U		// Data type location in SPI packet
#define SPI_CH1				0U		// SPI ch1
#define SPI_CH2				1U		// SPI ch2
#define SPI_CH_MAX			2U		// Number of SPI channels
#define SPI_CH1_DESTINATION	0x1A	// The channel to which the destination of the forwarding request is connected
#define SPI_CH2_DESTINATION	0x05	// The channel to which the destination of the forwarding request is connected
/* SPI Interface END */

/* Public variables ----------------------------------------------------------*/
/* USER CODE BEGIN Variables */
extern rbuf_t can_to_spi_data;
extern rbuf_t tcms_to_spi_data;
extern rbuf_t dgns_to_spi_data;
#if (ACC_ADD)
extern rbuf_t acc_to_spi_data;
#endif

/* USER CODE END Variables */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
/* USER CODE END Variables */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
void Spi_rx_data_process(uint8_t ch);
uint8_t Packet_Verify(uint8_t *data, uint8_t ch);
uint8_t CRC_check(uint8_t *pbuf, uint8_t type, uint16_t size);
#if 0
void Error_print_osStatus_t(uint8_t msg[], osStatus_t status);
#endif
#if (SPI_TX_TEST)
void Spi_tx_test(void);
#endif
/* USER CODE END FunctionPrototypes */

/* Public application code ---------------------------------------------------*/
/* USER CODE BEGIN Application */

void Init_Spi_Trailer(SPI_TX_Trailer *trailer)
{
	uint8_t month_name[12][4] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
	uint8_t month[4]	= {0, };
	uint8_t day[3]		= {0, };
	uint8_t year[3]		= {0, };
	uint8_t i;

	// version
	trailer->ver = (VERSION_MAJOR*100) + VERSION_MINOR;
	
	// build date
	memcpy(month, &board_config.build_date[0], 3);
	memcpy(day, &board_config.build_date[4], 2);
	memcpy(year, &board_config.build_date[9], 2);
	
	for(i = 0 ; i < 12 ; i++)
	{
		if(memcmp(month, month_name[i], 3) == 0)
	    {
	        trailer->build_mon = (uint8_t)(i + 1U);
			break;
	    }
	}
	trailer->build_day	= atoi(day);
	trailer->build_year	= atoi(year);
}


/*---------------------------------------------------------------------------
|  FUNCTIONS  : spi_tx_proc
|  BRIEF      : SPI transmit function.
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void spi_tx_proc(void)
{
#if !(SPI_TX_TEST)
	uint32_t evt;
	osStatus_t status;
	uint8_t can_msg[SPI_DATA_SIZE] = {0, };
	uint16_t spi_data_size = 0;
	uint8_t tcms_msg[SPI_DATA_SIZE] = {0, };
	uint8_t dgns_msg[SPI_DATA_SIZE] = {0, };
#if (ACC_ADD)
	uint8_t acc_msg[SPI_DATA_SIZE] = {0, };
#endif
	uint16_t eth_msg_size = 0;
	uint8_t spi_tx_data[SPI_DATA_SIZE] = {0, };
	SPI_TX_Header   Header = {0, };
    SPI_TX_Trailer  Trailer = {0, };
	uint8_t seq = 0U;
	uint32_t crc;

	/* init trailer */
	Init_Spi_Trailer(&Trailer);

	/* Infinite loop */
	for(;;)
	{
		evt = osEventFlagsWait(spi_tx_evtHandle, 0x001FU, osFlagsWaitAny, osWaitForever);
		if(EVENT_CHECK(evt, SPI_TX_EVT_CAN_MSG))
		{
			while(rbuf_isin(&can_to_spi_data))
			{
				rbuf_get(&can_to_spi_data, can_msg, SPI_DATA_SIZE);
				memset(spi_tx_data, 0, SPI_DATA_SIZE);
				
				/* Write Header */
				Header.type = can_msg[CAN_DATA_TYPE];
				if((Header.type != DEC_to_ATO) && (Header.type != TEST_to_CPU))
				{
					spi_data_size = ((can_msg[CAN_TOTAL_NUM] - 2) * 8) - can_msg[CAN_DUMMY_SIZE];
				}
				else
				{
					spi_data_size = (can_msg[CAN_TOTAL_NUM] * 8);
				}
				Header.size  = spi_data_size + SPI_FRAME_SIZE;
				Header.seq  = seq;
				seq = (seq < SEQ_MAX) ? (seq + 1) : (SEQ_MIN);
				memcpy(spi_tx_data, (uint8_t*)&Header, SPI_HEADER_SIZE);

				/* Write Data */
				if((Header.type != DEC_to_ATO) && (Header.type != TEST_to_CPU))
				{
					memcpy(spi_tx_data + SPI_HEADER_SIZE, &can_msg[CAN_SPI_DATA_LOC], spi_data_size);
				}
				else
				{
					memcpy(spi_tx_data + SPI_HEADER_SIZE, can_msg, spi_data_size);
				}

				/* Write Trailer */
				Trailer.status = board_fault.value;
				memcpy(spi_tx_data + SPI_HEADER_SIZE + spi_data_size, (uint8_t*)&Trailer, SPI_TRAILER_SIZE);

				/* Write CRC */
				crc = Csin_update_crc(crc32_init_val_csin, spi_tx_data, (Header.size - 2U));	// (-2U) : +SIZE_INFO_BYTE(2Byte) -CRC Size(4byte)
				memcpy(spi_tx_data + SPI_HEADER_SIZE + spi_data_size + SPI_TRAILER_SIZE, (uint8_t*)&crc, CRC_SIZE);

				/* Packet transmit */
				if(can_msg[CAN_DESTINATION] & SPI_CH1_DESTINATION)
				{
					spi_tx(&hspi1, spi_tx_data, (Header.size + SIZE_INFO_BYTE));
					PRINTF_SPI_DBG("[SPI TX Task] Send data to CPU #A (t:%d/s:%d)\r\n", Header.type, Header.seq);
				}
				if(can_msg[CAN_DESTINATION] & SPI_CH2_DESTINATION)
				{
					spi_tx(&hspi5, spi_tx_data, (Header.size + SIZE_INFO_BYTE));
					PRINTF_SPI_DBG("[SPI TX Task] Send data to CPU #B (t:%d/s:%d)\r\n", Header.type, Header.seq);
				}
				
				if ((com_flag & COM_FLAG_SPI_TX) == COM_FLAG_SPI_TX)
				{
					HEXA_View_new((uint8_t *)"[SPI TX Task] CAN Data", spi_tx_data, (Header.size + SIZE_INFO_BYTE), 8);
				}
				osDelay(3);
			}
		}
		if(EVENT_CHECK(evt, SPI_TX_EVT_TCMS_MSG))
		{
			while(rbuf_isin(&tcms_to_spi_data))
			{
				rbuf_get(&tcms_to_spi_data, tcms_msg, SPI_DATA_SIZE);
				memset(spi_tx_data, 0, SPI_DATA_SIZE);
				
				/* Write Header */
				eth_msg_size = TCMS_PACKET_SIZE;
				Header.size  = eth_msg_size + SPI_FRAME_SIZE;
				Header.type = TCMS_SDR;
				Header.seq  = seq;
				seq = (seq < SEQ_MAX) ? (seq + 1) : (SEQ_MIN);
				memcpy(spi_tx_data, (uint8_t*)&Header, SPI_HEADER_SIZE);

				/* Write Data */
				memcpy(spi_tx_data + SPI_HEADER_SIZE, tcms_msg, eth_msg_size);

				/* Write Trailer */
				Trailer.status = board_fault.value;
				memcpy(spi_tx_data + SPI_HEADER_SIZE + eth_msg_size, (uint8_t*)&Trailer, SPI_TRAILER_SIZE);

				/* Write CRC */
				crc = Csin_update_crc(crc32_init_val_csin, spi_tx_data, (Header.size - 2U));	// (-2U) : +SIZE_INFO_BYTE(2Byte) -CRC Size(4byte)
				memcpy(spi_tx_data + SPI_HEADER_SIZE + eth_msg_size + SPI_TRAILER_SIZE, (uint8_t*)&crc, CRC_SIZE);

				/* Packet transmit */
				spi_tx(&hspi1, spi_tx_data, (Header.size + SIZE_INFO_BYTE));
				spi_tx(&hspi5, spi_tx_data, (Header.size + SIZE_INFO_BYTE));
				PRINTF_SPI_DBG("[SPI TX Task] tcms Send data to CPU #A (t:%d/s:%d)\r\n", Header.type, Header.seq);
	
				if ((com_flag & COM_FLAG_SPI_TX) == COM_FLAG_SPI_TX)
				{
					HEXA_View_new((uint8_t *)"[SPI TX Task] TCMS_Ethernet Data", spi_tx_data, (Header.size + SIZE_INFO_BYTE), 8);
				}
				osDelay(3);
			}
		}
		if(EVENT_CHECK(evt, SPI_TX_EVT_DGNS_MSG))
		{
			while(rbuf_isin(&dgns_to_spi_data))
			{
				rbuf_get(&dgns_to_spi_data, dgns_msg, SPI_DATA_SIZE);
				memset(spi_tx_data, 0, SPI_DATA_SIZE);
				
				/* Write Header */
				eth_msg_size = DGNS_PACKET_SIZE;
				Header.size  = eth_msg_size + SPI_FRAME_SIZE;
				Header.type = Always_Log;
				Header.seq  = seq;
				seq = (seq < SEQ_MAX) ? (seq + 1) : (SEQ_MIN);
				memcpy(spi_tx_data, (uint8_t*)&Header, SPI_HEADER_SIZE);

				/* Write Data */
				memcpy(spi_tx_data + SPI_HEADER_SIZE, dgns_msg, eth_msg_size);

				/* Write Trailer */
				Trailer.status = board_fault.value;
				memcpy(spi_tx_data + SPI_HEADER_SIZE + eth_msg_size, (uint8_t*)&Trailer, SPI_TRAILER_SIZE);

				/* Write CRC */
				crc = Csin_update_crc(crc32_init_val_csin, spi_tx_data, (Header.size - 2U));	// (-2U) : +SIZE_INFO_BYTE(2Byte) -CRC Size(4byte)
				memcpy(spi_tx_data + SPI_HEADER_SIZE + eth_msg_size + SPI_TRAILER_SIZE, (uint8_t*)&crc, CRC_SIZE);

				/* Packet transmit */
				if(dgns_msg[DGNS_CPU_LOG] == DGNS_CPU_LOC_A)
				{
					spi_tx(&hspi1, spi_tx_data, (Header.size + SIZE_INFO_BYTE));	// DGNS communicates with "CPU #A"
					PRINTF_SPI_DBG("[SPI TX Task] dgns send data to CPU #A (t:%d/s:%d)\r\n", Header.type, Header.seq);
				}
				else if(dgns_msg[DGNS_CPU_LOG] == DGNS_CPU_LOC_B)
				{
					spi_tx(&hspi5, spi_tx_data, (Header.size + SIZE_INFO_BYTE));	// DGNS communicates with "CPU #A"
					PRINTF_SPI_DBG("[SPI TX Task] dgns send data to CPU #B (t:%d/s:%d)\r\n", Header.type, Header.seq);
				}
				
				if ((com_flag & COM_FLAG_SPI_TX) == COM_FLAG_SPI_TX)
				{
					HEXA_View_new((uint8_t *)"[SPI TX Task] DGNS_Ethernet Data", spi_tx_data, (Header.size + SIZE_INFO_BYTE), 8);
				}
				osDelay(3);
			}
		}
#if (ACC_ADD)
		if(EVENT_CHECK(evt, SPI_TX_EVT_ACC_MSG))
		{
			while(rbuf_isin(&acc_to_spi_data))
			{
				rbuf_get(&acc_to_spi_data, acc_msg, 4U);
				memset(spi_tx_data, 0, SPI_DATA_SIZE);

				/* Write Header */
				Header.size = 18U;
				Header.type = Accelerometer;
				Header.seq  = seq;
				seq = (seq < SEQ_MAX) ? (seq + 1) : (SEQ_MIN);
				memcpy(spi_tx_data, (uint8_t*)&Header, SPI_HEADER_SIZE);

				/* Write Data */
				memcpy(spi_tx_data + SPI_HEADER_SIZE, acc_msg, 4U);

				/* Write Trailer */
				Trailer.status = board_fault.value;
				memcpy(spi_tx_data + SPI_HEADER_SIZE + 4U, (uint8_t*)&Trailer, SPI_TRAILER_SIZE);

				/* Write CRC */
				crc = Csin_update_crc(crc32_init_val_csin, spi_tx_data, (Header.size - 2U));	// (-2U) : +SIZE_INFO_BYTE(2Byte) -CRC Size(4byte)
				memcpy(spi_tx_data + SPI_HEADER_SIZE + 4U + SPI_TRAILER_SIZE, (uint8_t*)&crc, CRC_SIZE);

				/* Packet transmit */
				spi_tx(&hspi1, spi_tx_data, (Header.size + SIZE_INFO_BYTE));
				PRINTF_SPI_DBG("[SPI TX Task] Send data to CPU #A (t:%d/s:%d)\r\n", Header.type, Header.seq);

				if((Com_Id_Setting_Flag == ATC1_COM_ID) || (Com_Id_Setting_Flag == ATC2_COM_ID))
				{
					spi_tx(&hspi5, spi_tx_data, (Header.size + SIZE_INFO_BYTE));
					PRINTF_SPI_DBG("[SPI TX Task] Send data to CPU #B (t:%d/s:%d)\r\n", Header.type, Header.seq);
				}
				
				if ((com_flag & COM_FLAG_SPI_TX) == COM_FLAG_SPI_TX)
				{
					HEXA_View_new((uint8_t *)"[SPI TX Task] CAN Data", spi_tx_data, (Header.size + SIZE_INFO_BYTE), 8);
				}
			}
		}
#endif
		if(EVENT_CHECK(evt, SPI_TX_EVT_EVENT_LOG))
		{
			// Save event log Ack
		}
		if(EVENT_CHECK(evt, SPI_TX_EVT_ALWAY_LOG))
		{
			// Save alway log Ack
		}
	}
#else	// SPI_TX_DEBUG
	Spi_tx_test();
#endif
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : spi_rx_proc
|  BRIEF      : SPI receive function.
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void spi_rx_proc(void)
{
	uint32_t evt;

	/* Infinite loop */
	for(;;)
	{
		evt = osEventFlagsWait(spi_rx_evtHandle, 0x0003U, osFlagsWaitAny, osWaitForever);
		if(EVENT_CHECK(evt, SPI1_RX_EVT))
		{
			//osMutexAcquire(Spi_MutexHandle, osWaitForever);	/* CPU -> COM SPI1_Receive Communication -> Mutex Acquire */
			Spi_rx_data_process(SPI_CH1);
		}
		if(EVENT_CHECK(evt, SPI2_RX_EVT))
		{
			//osMutexAcquire(Spi_MutexHandle, osWaitForever);	/* CPU -> COM SPI2_Receive Communication -> Mutex Acquire */
			Spi_rx_data_process(SPI_CH2);
		}
		//osMutexRelease(Spi_MutexHandle);	/* CPU -> COM SPI1 or SPI2 Receive Communication -> Mutex Release */
	}
}
/* USER CODE END Application */

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Spi_rx_data_process
|  BRIEF      : Process the received data.
|  PARAMETERS : SPI Chennal
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Spi_rx_data_process(uint8_t ch)
{
	SPI_RX_Packet buf = {0,};
	//deta test code
#if 0	
	static int bfdistance = 0;
	static int afdistance = 0;
#endif

	if(ch == SPI_CH1)
	{
		rbuf_get(&s4_rbuffer, buf.data, SPI_DATA_SIZE);
	}
	else
	{
		rbuf_get(&s2_rbuffer, buf.data, SPI_DATA_SIZE);
	}
#if 0	/* SPI_LoopBack Test */
	Spi_To_Dgns_Msg_Put(buf.data);
	PRINTF_SPI_DBG("[SPI RX%d Task] DGNS SD Data receive OK.\r\n", ch);
	
	if ((com_flag & COM_FLAG_SPI_RX) == COM_FLAG_SPI_RX)
	{
		HEXA_View_new((uint8_t *)"[SPI RX Task] DGNS SD Data", buf.data, buf.header.len + SIZE_INFO_BYTE, 8); // sizeof(SPI_Packet) -> buf.header.len
	}
#else
	if(Packet_Verify(buf.data, ch) == 0U)
	{
		switch(buf.header.type)
		{
		case Event_Log:
			/* Save event log */
			break;
		case Always_Log:
			/* Save always log */
#if 0	/* SPI_TO_DGNS TEST.. */
			Spi_To_Dgns_Msg_Put(buf.data);
			PRINTF_SPI_DBG("[SPI RX%d Task] DGNS SD Data receive OK.\r\n", ch);

			if ((com_flag & COM_FLAG_SPI_RX) == COM_FLAG_SPI_RX)
			{
				HEXA_View_new((uint8_t *)"[SPI RX Task] DGNS SD Data", buf.data, buf.header.len + SIZE_INFO_BYTE, 8); // sizeof(SPI_Packet) -> buf.header.len
			}
#endif
			break;
		case TCMS_SD:
			/* SD data transmission over Ethernet */
			Spi_To_Tcms_MSG_Put(buf.data);
			PRINTF_SPI_DBG("[SPI RX%d Task] TCMS SD Data receive OK.\r\n", ch);

			if ((com_flag & COM_FLAG_SPI_RX) == COM_FLAG_SPI_RX)
			{
				HEXA_View_new((uint8_t *)"[SPI RX Task] TCMS SD Data", buf.data, buf.header.len + SIZE_INFO_BYTE, 8); // sizeof(SPI_Packet) -> buf.header.len
			}
			break;
		case SET_LOC:
			/* Board Location set */
			if(Get_board_location() == 0)
			{
				Set_board_location(buf.header.loc);
			}
			if ((com_flag & COM_FLAG_SPI_RX) == COM_FLAG_SPI_RX)
			{
				HEXA_View_new((uint8_t *)"[SPI RX Task] Board ID Setting Data", buf.data, buf.header.len + SIZE_INFO_BYTE, 8); // sizeof(SPI_Packet) -> buf.header.len
			}
			break;
#if 1
		case ATO_to_DEC:
			Spi_To_Can_Dec_MSG_Put(buf.data);
			PRINTF_SPI_DBG("[SPI RX%d Task] CPU Data receive OK (t:%d,s:%d)\r\n", ch, buf.header.type, buf.header.seq);

			if ((com_flag & COM_FLAG_SPI_RX) == COM_FLAG_SPI_RX)
			{
				HEXA_View_new((uint8_t *)"[SPI RX Task] CPU Data", buf.data, buf.header.len + SIZE_INFO_BYTE, 8); // sizeof(SPI_Packet) -> buf.header.len
			}
			break;
#endif
		default:
			/* device-to-device communication */
			if(buf.header.type < Data_Type_MAX)
			{
#if 0	/* DETA test code */
				if(buf.header.type == ATC_to_ATO)
				{
					afdistance = *(int *)&buf.data[27];
					
					if(bfdistance > afdistance)
					{
						mprintf("bf Distance : %d, af Distance : %d\r\n", bfdistance, afdistance);
						bfdistance = afdistance;
					}
				}
#endif
				Spi_To_Can_MSG_Put(buf.data);
				PRINTF_SPI_DBG("[SPI RX%d Task] CPU Data receive OK (t:%d,s:%d)\r\n", ch, buf.header.type, buf.header.seq);

				if ((com_flag & COM_FLAG_SPI_RX) == COM_FLAG_SPI_RX)
				{
					HEXA_View_new((uint8_t *)"[SPI RX Task] CPU Data", buf.data, buf.header.len + SIZE_INFO_BYTE, 8); // sizeof(SPI_Packet) -> buf.header.len
				}
			}
			else
			{
				PRINTF_SPI_DBG("[SPI RX%d Task] Invalid data type. [%d]\r\n", ch, buf.header.type);
			}
			break;
		}
	}
#endif
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : Packet_Verify
|  BRIEF      : Packet CRC, Seq verification
|  PARAMETERS : Packet pointer, Packet length
|  RETURNS    : verification result
+----------------------------------------------------------------------------*/
uint8_t Packet_Verify(uint8_t *data, uint8_t ch)
{
	uint32_t rcv_crc32, calc_crc32;
	uint16_t len;
	uint8_t ret = 0;
	static uint8_t seq[SPI_CH_MAX][Data_Type_MAX] = {0, };
	static uint8_t seq_err_cnt[SPI_CH_MAX][Data_Type_MAX] = {0, };

//	mprintf("[SPI RX] c:%d, t:%d, s:%d\n", ch+1, data[SPI_DATA_TYPE_LOC], data[SPI_SEQ_LOC]);

	/* CRC Check */
	len = *(uint16_t*)data + SIZE_INFO_BYTE;
	if(len > SPI_DATA_SIZE)
	{
		ret = 1U;
		PRINTF_SPI_DBG("[SPI RX Task] CH%d Data Size is long %d\r\n", (ch + 1U), len);
	}
	else
	{
#if 0
		rcv_crc32 = *(uint32_t*)&data[len - CRC_SIZE];
		calc_crc32 = Csin_update_crc(crc32_init_val_csin, data, ((unsigned int)len) - CRC_SIZE);

		if(calc_crc32 !=rcv_crc32)
		{
			ret = 2U;
			if(dbg_flag & DBG_FLAG_DEBUG_ERR )
			{
				mprintf("[SPI RX Task] CH%d CRC ERROR\r\n-recv : 0x%08X\r\n-calc : 0x%08X\r\n\r\n",
					(ch + 1U), rcv_crc32, calc_crc32);
				HEXA_View_new((uint8_t *)"[SPI RX Task] CRC Err", data, len, 8);
			}
		}
		else
#endif
		{
			/* Seq Check */
			if(++seq[ch][data[SPI_DATA_TYPE_LOC]] == data[SPI_SEQ_LOC])
			{
				seq_err_cnt[ch][data[SPI_DATA_TYPE_LOC]] = 0;
			}
			else
			{
				if(seq_err_cnt[ch][data[SPI_DATA_TYPE_LOC]] < 5)
				{
					seq_err_cnt[ch][data[SPI_DATA_TYPE_LOC]]++;
				}
				else
				{
					if(dbg_flag & DBG_FLAG_DEBUG_ERR )
					{
						mprintf("[SPI RX Task] CH%d type %d Seq Err(prev:%d,curr:%d)\r\n",
							(ch + 1U), data[SPI_DATA_TYPE_LOC], seq[ch][data[SPI_DATA_TYPE_LOC]], data[SPI_SEQ_LOC]);
						HEXA_View_new((uint8_t *)"[SPI RX Task] CRC Err", data, len, 8);
					}
				}
			}

			seq[ch][data[SPI_DATA_TYPE_LOC]] = data[SPI_SEQ_LOC];
		}
	}

	return ret;
}

/*---------------------------------------------------------------------------
|  FUNCTIONS  : CRC_check
|  BRIEF      : Packet CRC verification
|  PARAMETERS : Packet pointer, Packet size
|  RETURNS    : verification result
+----------------------------------------------------------------------------*/
uint8_t CRC_check(uint8_t *pbuf, uint8_t type, uint16_t size)
{
	uint32_t rcv_crc32, calc_crc32;
	uint8_t ret = 0;
	
	rcv_crc32 = *(uint32_t*)&pbuf[size - CRC_SIZE];
	calc_crc32 = Csin_update_crc(crc32_init_val_csin, pbuf, ((unsigned int)size) - CRC_SIZE);

	if(calc_crc32 !=rcv_crc32)
	{
		ret = 1U;
		PRINTF_ERROR("[SPI TX Task] type : %d, CRC ERROR\r\n-receive     : 0x%08X\r\n-calculation : 0x%08X\r\n\r\n", type, rcv_crc32, calc_crc32);
	}

	return ret;
}

#if 0
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Error_print_osStatus_t
|  BRIEF      : Print the error type of osStatus_t
|  PARAMETERS : Print message, osStatus_t
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Error_print_osStatus_t(uint8_t msg[], osStatus_t status)
{
	mprintf("%s", msg);
	switch (status)
	{
	case osError:
		mprintf("osError\r\n");
		break;
	case osErrorTimeout:
		mprintf("osErrorTimeout\r\n");
		break;
	case osErrorResource:
		mprintf("osErrorResource\r\n");
		break;
	case osErrorParameter:
		mprintf("osErrorParameter\r\n");
		break;
	case osErrorNoMemory:
		mprintf("osErrorNoMemory\r\n");
		break;
	case osErrorISR:
		mprintf("osErrorISR\r\n");
		break;
	case osStatusReserved:
		mprintf("osStatusReserved\r\n");
		break;
	}
}
#endif

#if (SPI_TX_TEST)
/*---------------------------------------------------------------------------
|  FUNCTIONS  : Spi_tx_test
|  BRIEF      : SPI send test
|  PARAMETERS : None
|  RETURNS    : None
+----------------------------------------------------------------------------*/
void Spi_tx_test(void)
{
	uint32_t crc;
	uint8_t seq;
	uint8_t test_data[40] = {0x26, 0x00, 0x01, 0x0F, 0x00, 0x02, 0xAA, 0xAA,
							 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA,
							 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA,
							 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA,
							 0xAA, 0xAA, 0xAA, 0xAA, 0x3F, 0xE9, 0xBA, 0x16};

	uint8_t test_data2[48] = {0x2E, 0x00, 0x01, 0x10, 0x02, 0x03, 0xAA, 0xAA,
							  0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA,
							  0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA,
							  0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA,
							  0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0xAA,
							  0xAA, 0xAA, 0xAA, 0xAA, 0x58, 0x5F, 0xDF, 0xE4};
						  
	uint8_t atc_data[64] = {0x3E, 0x00, 0x00, 0x02, 0x2E, 0x00, 0x00, 0x10,
							0x02, 0x02, 0x00, 0x33, 0x00, 0x00, 0x5A, 0x00,
							0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
							0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x00,
							0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
							0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
							0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
							0x64, 0x23, 0x04, 0x10, 0x00, 0x00, 0x00, 0x00};

	for(;;)
	{
		atc_data[2] = atc_data[6] = seq;
		seq = (seq < SEQ_MAX) ? (seq + 1) : (SEQ_MIN);

		crc = Csin_update_crc(crc32_init_val_csin, &atc_data[4], 44U);
		memcpy(&atc_data[48], (uint8_t*)&crc, CRC_SIZE);

		crc = Csin_update_crc(crc32_init_val_csin, atc_data, 60U);
		memcpy(&atc_data[60], (uint8_t*)&crc, CRC_SIZE);

		spi_tx(&hspi1, atc_data, 64);

		osDelay(1000);
		
		//spi_tx(&hspi1, test_data, 40);
		//spi_tx(&hspi5, test_data, 40);
		//HEXA_View_new((uint8_t *)"[SPI TX Task] TEST Data", test_data, sizeof(test_data),8);

		//osDelay(1000);

		//spi_tx(&hspi1, test_data2, 48);
		///spi_tx(&hspi5, test_data2, 48);
		//HEXA_View_new((uint8_t *)"[SPI TX]", test_data2, sizeof(test_data2),8);

		//osDelay(1000);
	}
}
#endif
/* USER CODE END Application */

