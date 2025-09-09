/**
  ******************************************************************************
  * @file    Board_Config.c
  * @author  Won-Jun, Jo
  * @email	 wjjo@csin.kr
  * @version V1.0
  * @date    2024.07.26
  * @brief   Board Configuration Information *.c file
  ******************************************************************************
  * @attention
  *		V1.0		initial version
  *
  * <h2><center>&copy; COPYRIGHT 2017 CSIN TECH</center></h2>
  ******************************************************************************
  */ 

#include <stdio.h>
#include <string.h>
#include "Board_Config.h"

#if 0
volatile char start_mark[START_MARK_SIZE] __attribute__((section("Board_Config"))) = IMAGE_START_MARK;
volatile char project_code[PROJECT_CODE_SIZE] __attribute__((section("Board_Config"))) = IMAGE_PROJ_CODE;    
volatile char board_kind[BOARD_KIND_SIZE] __attribute__((section("Board_Config"))) = IMAGE_BOARD_KIND;
volatile char fimware_ver_major __attribute__((section("Board_Config"))) = VERSION_MAJOR;
volatile char fimware_ver_minor __attribute__((section("Board_Config"))) = VERSION_MINOR;
volatile char build_date[BUILD_DATE_SIZE] __attribute__((section("Board_Config"))) = __DATE__;
volatile char build_time[BUILD_TIME_SIZE] __attribute__((section("Board_Config"))) = __TIME__;
volatile char reserved_space[RESERVED_SPACE_SIZE] __attribute__((section("Board_Config"))) = {0x00U, 0x00, 0x00};
volatile char end_mark[END_MARK_SIZE] __attribute__((section("Board_Config"))) = IMAGE_END_MARK;
#else
//const BoardConfig board_config __attribute__((section("Board_Config"))) = {
const BoardConfig board_config = {
	.start_mark			= "START",
	.project_code		= "21018-RS11",
	.board_kind			= "MEM",
	.fimware_ver_major	= VERSION_MAJOR,
	.fimware_ver_minor	= VERSION_MINOR,
	.build_date			= __DATE__,
	.build_time			= __TIME__,
	.reserved_space		= { 0x00, },
	.end_mark			= "END",
};
#endif
/******************* (C) COPYRIGHT 2013 CSIN TECH *****END OF FILE***********/
