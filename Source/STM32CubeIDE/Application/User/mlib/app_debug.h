#ifndef __APP_DEBUG_H_
#define __APP_DEBUG_H_
////////////////////////////////////////////////////////////////
#include "project_def.h"
#include "CSIN_TYPE.h"
////////////////////////////////////////////////////////////////

//	CONSOLE TEXT COLOR
#define C_DEFAULT		"\033[m"
#define C_WHITE			"\033[1;37;21m"
#define C_BLACK			"\033[0;30m"
#define C_RED			"\033[0;31m"
#define C_GREEN			"\033[0;32m"
#define C_YELLOW		"\033[0;33m"
#define C_BLUE			"\033[0;34m"
#define C_PURPLE		"\033[0;35m"
#define C_CYAN			"\033[0;36m"
#define C_LIGHTGRAY		"\033[0;37m"
#define C_DARKGRAY		"\033[1;30m"
#define C_LIGHTRED		"\033[1;31m"
#define C_LIGHTGREEN	"\033[1;32m"
#define C_LIGHTYELLOW	"\033[1;33m"
#define C_LIGHTBLUE		"\033[1;34m"
#define C_LIGHTPURPLE	"\033[1;35m"
#define C_LIGHTCYAN		"\033[1;36m"
#define C_BG_BLACK		"\033[40m"
#define C_BG_RED		"\033[41m"
#define C_BG_GREEN		"\033[42m"
#define C_BG_YELLOW		"\033[43m"
#define C_BG_BLUE		"\033[44m"
#define C_BG_PURPLE		"\033[45m"
#define C_BG_CYAN		"\033[46m"
#define C_BG_LIGHTGRAY	"\033[47m"

#define GET_SYSTEM_TICK()	(os_time)

//	LOG OUTPUT
#define LOG_N(...)
#define LOG_FL(fmt, ...)	{ mprintf("(%s:%d) " fmt, __func__, __LINE__, ##__VA_ARGS__); }

	#define LOG_DLOG	LOG_N
#if 0
	#define PRINTF(...)			{mprintf(__VA_ARGS__);}
	#define PRINTF_CAN_TX(...)	{if((dbg_flag & COM_FLAG_CAN_TX )) {mprintf(__VA_ARGS__);}}
	#define PRINTF_CAN_RX(...)	{if((dbg_flag & COM_FLAG_CAN_RX )) {mprintf(__VA_ARGS__);}}
	#define PRINTF_SPI_TX(...)	{if((dbg_flag & COM_FLAG_SPI_TX )) {mprintf(__VA_ARGS__);}}
	#define PRINTF_SPI_RX(...)	{if((dbg_flag & COM_FLAG_SPI_RX )) {mprintf(__VA_ARGS__);}}
	#define PRINTF_ETH_TX(...)	{if((dbg_flag & COM_FLAG_ETH_TX )) {mprintf(__VA_ARGS__);}}
	#define PRINTF_ETH_RX(...)	{if((dbg_flag & COM_FLAG_ETH_RX )) {mprintf(__VA_ARGS__);}}
	#define DBG_SRC_ERROR(src)	{ src }
#endif	
#endif	// __APP_DEBUG_H_



