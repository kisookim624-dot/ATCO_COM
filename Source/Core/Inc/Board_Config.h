/**
  ******************************************************************************
  * @file    Board_Config.h
  * @author  Won-Jun, Jo
  * @email	 wjjo@csin.kr
  * @version V1.0
  * @date    2024.07.26
  * @brief   Board Configuration Information Header
  ******************************************************************************
  * @attention
  *		V1.0		initial version
  *
  * <h2><center>&copy; COPYRIGHT 2017 CSIN TECH</center></h2>
  ******************************************************************************
  */ 

  
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __BOARD_CONFIG_H
#define __BOARD_CONFIG_H

/* ------------------------------- Includes ----------------------------------*/
//#include "Project.h"
#include "stm32f7xx.h"
/* ------------------------------- Includes End ------------------------------*/


/* ------------------------------- Exported defines --------------------------*/
#define START_MARK_SIZE		 5U
#define PROJECT_CODE_SIZE	16U
#define BOARD_KIND_SIZE		10U
#define BUILD_DATE_SIZE		15U
#define BUILD_TIME_SIZE		10U
#define RESERVED_SPACE_SIZE  3U
#define END_MARK_SIZE		 3U

#define IMAGE_START_MARK    "START"
#define IMAGE_PROJ_CODE     "22001-RS11"
#define IMAGE_BOARD_KIND    "COM"
#define IMAGE_END_MARK      "END"

#define VERSION_MAJOR		1U    /* Major Version */
#define VERSION_MINOR		0U    /* Minor Version */
/* ------------------------------- Exported defines End ----------------------*/


/* ------------------------------- Exported types ----------------------------*/
/* ------------------------------- Exported types End ------------------------*/


/* ------------------------------- Exported constants ------------------------*/
/* ------------------------------- Exported constants End --------------------*/


/* ------------------------------- Exported macro ----------------------------*/
/* ------------------------------- Exported macro End ------------------------*/


/* ------------------------------- Exported variables --------------------------*/
#if 0
extern volatile char start_mark[START_MARK_SIZE];
extern volatile char project_code[PROJECT_CODE_SIZE];
extern volatile char board_kind[BOARD_KIND_SIZE];
extern volatile char fimware_ver_major;
extern volatile char fimware_ver_minor;
extern volatile char build_date[BUILD_DATE_SIZE];
extern volatile char build_time[BUILD_TIME_SIZE];
extern volatile char reserved_space[RESERVED_SPACE_SIZE];
extern volatile char end_mark[END_MARK_SIZE];
#else
typedef struct __packed {
	uint8_t start_mark[START_MARK_SIZE];			// mark start
	uint8_t project_code[PROJECT_CODE_SIZE];		// project code
	uint8_t board_kind[BOARD_KIND_SIZE];			// board kind(name)
	uint8_t fimware_ver_major;						// version
	uint8_t fimware_ver_minor;						// version
	uint8_t build_date[BUILD_DATE_SIZE];			// build date
	uint8_t build_time[BUILD_TIME_SIZE];			// build time
	uint8_t reserved_space[RESERVED_SPACE_SIZE];	// reserved
	uint8_t end_mark[END_MARK_SIZE];				// mark end
} BoardConfig;

//extern const BoardConfig board_config __attribute__((section("Board_Config")));
extern const BoardConfig board_config;
#endif
/* ------------------------------- Exported variables End --------------------*/


/* ------------------------------- Exported functions ----------------------- */


#endif /* __BOARD_CONFIG_H */

/******************* (C) COPYRIGHT 2013 CSIN TECH *****END OF FILE***********/
