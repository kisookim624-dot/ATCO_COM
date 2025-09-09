/*
 * dgns.h
 *
 *  Created on: 2023. 1. 2.
 *      Author: user
 */

#ifndef APPLICATION_USER_MLIB_DGNS_H_
#define APPLICATION_USER_MLIB_DGNS_H_

/* defined -----------------------------------------------------------*/
#define DGNS_W5300_SOCKET_NUMBER	0
/* Dgns_Cpu_to_Eth TX DATA SIZE */
#define DGNS_SD_DATA_SIZE	6
#define DGNS_SD_DATA 8

/*OP 코드 정의 Start ------------------------------------------------------------*/
/*SW버전 관련 ------------------------------------------------------------*/
#define MAIN_OP_SWVER				0x01U
/*SW업데이트 관련 ------------------------------------------------------------*/
#define MAIN_OP_UPDATE				0x02U
/*Time 설정 및 읽어오기 관련----------------------------------------------------*/
#define MAIN_OP_TIME				0x03U
/*차량번호--------------------------------------------------------------------*/
#define MAIN_OP_TRAIN				0x04U
/*이벤트 로그기록 다운로드관련--------------------------------------------------------*/
#define MAIN_OP_EVTLOGDWN			0x05U
/*상시 로그기록 다운로드관련--------------------------------------------------------*/
#define MAIN_OP_LOGDWN				0x06U

/*CPU 보드 테스트모드 On--------------------------------------------------------*/
#define MAIN_OP_TESTON				0x10U
/*CPU 보드 테스트모드 Off--------------------------------------------------------*/
#define MAIN_OP_TESTOFF				0x11U
/*Test. VO 출력 On --------------------------------------------------------*/
#define MAIN_OP_VOON				0x12U
/*Test. VO 출력 Off--------------------------------------------------------*/
#define MAIN_OP_VOOFF				0x13U
/*Test. DO 출력 On--------------------------------------------------------*/
#define MAIN_OP_DOON				0x14U
/*Test. DO 출력 Off--------------------------------------------------------*/
#define MAIN_OP_DOOFF				0x15U
/*Test. 1->2계 절환--------------------------------------------------------*/
#define MAIN_OP_1TO2				0x16U
/*Test. 2->1계 절환--------------------------------------------------------*/
#define MAIN_OP_2TO1				0x17U
/*Test. ATS 모드 설정--------------------------------------------------------*/
#define MAIN_OP_ATSMODE				0x18U
/*Test. ATC 모드 설정--------------------------------------------------------*/
#define MAIN_OP_ATCMODE				0x19U
/*Test. 상태정보 요청--------------------------------------------------------*/
#define MAIN_OP_STATUS				0x1AU
/*Test. 강제 고장 발생 -----------------------------------------------------*/ 
#define MAIN_OP_FAULT				0x1BU
/*파라미터 관련 --------------------------------------------------------*/
#define MAIN_OP_PARAMETER			0x20U
/*테스트 보드 전원 관련 --------------------------------------------------------*/
#define MAIN_OP_TSTBD_POWER			0x30U
/*테스트 보드 전원 관련 --------------------------------------------------------*/
#define MAIN_OP_SPEED_REQ			0x31U
/*MAC 주소 확인 및 설정 --------------------------------------------------------*/
#define MAIN_OP_MACADDR				0x32U
/*OP 코드 정의 End ------------------------------------------------------------*/
/* defined end-----------------------------------------------------------*/

/* typedef -----------------------------------------------------------*/
typedef struct __attribute__((packed))
{
    uint32_t net_id;
    uint8_t  op_code;
    uint8_t  sub_code;
    uint16_t packet_len;
    uint8_t  data;
}DGNS_SDR_FRAME;

typedef struct __attribute__((packed))
{
	uint8_t  dgns_sdr_data[9];
	uint32_t crc32_val;
} DGNS_SDR_T;

//__attribute__((packed))
typedef struct	/* DGNS_SD DATA Create..  Total Data ->  */
{
	uint8_t  dgns_sd_data[512];
} DGNS_ATC_SD_T;


typedef enum {
	DGNS_NO_ERR					=  0,
	DGNS_ERR					= (DGNS_NO_ERR-1),
	DGNS_ERR_BUFFER_EMPTY		= (DGNS_ERR-1),
	DGNS_ERR_BUFFER_FULL		= (DGNS_ERR_BUFFER_EMPTY-1),
	DGNS_ERR_PARAM				= (DGNS_ERR_BUFFER_FULL-1),
	DGNS_ERR_PKT_COMID			= (DGNS_ERR_PARAM-1),
	DGNS_ERR_PKT_CRC			= (DGNS_ERR_PKT_COMID-1),
	DGNS_ERR_PKT_MSG_TYPE		= (DGNS_ERR_PKT_CRC-1),
	DGNS_ERR_PKT_SEQ_CNT		= (DGNS_ERR_PKT_MSG_TYPE-1),
	DGNS_ERR_PKT_SEQ_CNT_SAME	= (DGNS_ERR_PKT_SEQ_CNT-1),
	DGNS_ERR_PKT_SIZE			= (DGNS_ERR_PKT_SEQ_CNT_SAME-1),
	DGNS_ERR_QUEUE_POP			= (DGNS_ERR_PKT_SIZE-1),
	DGNS_ERR_QUEUE_PUSH			= (DGNS_ERR_QUEUE_POP-1),
	DGNS_ERR_SOCKET_BUSY		= (DGNS_ERR_QUEUE_PUSH-1),
	DGNS_ERR_SOCKET_CONNECT		= (DGNS_ERR_SOCKET_BUSY-1),
	DGNS_ERR_SOCKET_CREATE		= (DGNS_ERR_SOCKET_CONNECT-1),
	DGNS_ERR_SOCKET_DISCONNECT	= (DGNS_ERR_SOCKET_CREATE-1),
	DGNS_ERR_SOCKET_RECEIVE		= (DGNS_ERR_SOCKET_DISCONNECT-1),
} DGNS_ERR_E;
typedef int8_t	DGNS_ERR_T;
/* typedef end -----------------------------------------------------------*/

/* Global function prototypes -----------------------------------------------*/
void dgns_ethernet_init(void);
extern void Dgns_Process(void);
extern void dgns_tx_proc(void);
/* Global function prototypes end -----------------------------------------------*/

#endif /* APPLICATION_USER_MLIB_DGNS_H_ */
