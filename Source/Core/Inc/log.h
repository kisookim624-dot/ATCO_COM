/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    log.h
  * @brief   This file contains all the function prototypes for
  *          the log.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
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
#ifndef __LOG_H__
#define __LOG_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

/* USER CODE BEGIN Public defines */

/* USER CODE END Public defines */

/* USER CODE BEGIN Public typedef */
/* Board Fault status */
typedef struct
{
 	uint16_t	len;
	uint8_t		seq;
	uint8_t		dst;
	uint8_t		type;
	uint8_t		loc;
	
	uint16_t	date_year;
	uint8_t		date_month;
	uint8_t		date_day;
	uint8_t		time_hour;
	uint8_t		time_minute;
	uint8_t		time_second;
	
	uint8_t		event_type;
	uint16_t	event_code;
	uint32_t	event_data;
	uint32_t	distance;
	uint8_t		current_mode;
	uint8_t		freq_int;
	uint8_t		freq_dec;
	uint8_t		record_order1;
	uint8_t		record_order2;
	uint8_t		record_order3;
	uint8_t		record_order4;
	uint8_t		train_speed;
	uint8_t		spare[4];
	
	uint32_t	crc;
}__attribute__((packed)) Event_log;

typedef struct
{
 	uint16_t	len;
	uint8_t		seq;
	uint8_t		dst;
	uint8_t		type;
	uint8_t		loc;
	
	uint8_t		always_seq;
	uint16_t	date_year;
	uint8_t		date_month;
	uint8_t		date_day;
	uint8_t		time_hour;
	uint8_t		time_minute;
	uint8_t		time_second;
	
	uint8_t		ats_alarm;
	uint8_t		ats_code;
	uint8_t		ats_freq_realtime_int;
	uint8_t		ats_freq_realtime_dec;
	uint8_t		ats_freq_resonance_int;
	uint8_t		ats_freq_resonance_dec;
	
	uint8_t		nsd_freq_real_int;
	uint8_t		nsd_freq_real_dec;
	
	uint8_t		atc_code;
	uint8_t		atc_freq_real_int;
	uint8_t		atc_freq_real_dec;
	uint8_t		atc_signal_change_alarm;
	uint8_t		atc_signal_duty;
	uint8_t		atc_signal_continuous;

	uint8_t		tacho_ch1_pulse_count;
	uint8_t		tacho_ch2_pulse_count;
	uint8_t		tacho_ch3_pulse_count;
	uint8_t		tacho_ch4_pulse_count;
	
	uint8_t		tacho_ch1_speed_int;
	uint8_t		tacho_ch1_speed_dec;
	uint8_t		tacho_ch2_speed_int;
	uint8_t		tacho_ch2_speed_dec;
	uint8_t		tacho_ch3_speed_int;
	uint8_t		tacho_ch3_speed_dec;
	uint8_t		tacho_ch4_speed_int;
	uint8_t		tacho_ch4_speed_dec;
	
	uint8_t		tacho_ch1_decelation_int;
	uint8_t		tacho_ch1_decelation_dec;
	uint8_t		tacho_ch2_decelation_int;
	uint8_t		tacho_ch2_decelation_dec;
	uint8_t		tacho_ch3_decelation_int;
	uint8_t		tacho_ch3_decelation_dec;
	uint8_t		tacho_ch4_decelation_int;
	uint8_t		tacho_ch4_decelation_dec;

	uint16_t	ats_occlusion_distance;
	uint16_t	atc_occlusion_distance;
	uint32_t	total_distance;
	uint16_t	wheel_ack_response;
	uint8_t		osc_monitoring_overflow_cnt;

	uint8_t		ats_code_01;
	uint8_t		ats_code_01_count;
	uint8_t		ats_code_02;
	uint8_t		ats_code_02_count;
	uint8_t		ats_code_03;
	uint8_t		ats_code_03_count;
	uint8_t		ats_code_04;
	uint8_t		ats_code_04_count;
	uint8_t		ats_code_05;
	uint8_t		ats_code_05_count;
	uint8_t		ats_code_06;
	uint8_t		ats_code_06_count;
	uint8_t		ats_code_07;
	uint8_t		ats_code_07_count;
	uint8_t		ats_code_08;
	uint8_t		ats_code_08_count;

	uint16_t	atc_code_fail_count;
	uint16_t	atc_pulse_high_duty;
	uint16_t	atc_pulse_duty_fail_cnt;
	uint16_t	atc_no_code_cnt_01;
	uint16_t	atc_no_code_cnt_02;
	uint16_t	atc_no_code_cnt_03;

	uint8_t		spare087;
	uint8_t		spare088;
	uint8_t		spare089;
	uint8_t		spare090;
	uint8_t		spare091;
	uint8_t		spare092;

	uint16_t	atc_a_b_discord;
	uint8_t		atc_code_last_change_point;
	uint8_t		atc_code_change_cnt;
	
	uint8_t		vi_01_input;
	uint8_t		vi_02_input;
	uint8_t		di_input;
	uint8_t		vo_output;
	uint8_t		do_output;
	
	uint8_t		last_station_id;
	uint8_t		next_station_id;
	uint8_t		master_slave;
	uint8_t		active_status;

	uint8_t		board_comm_status1;
	uint8_t		board_comm_status2;

	uint8_t		speed_limit;
	uint8_t		adu_btn_value;

	uint8_t		opmode_select;
	uint8_t		opmode_change;
	uint8_t		ats_atc_opmode;
	uint8_t		opmode_select_status;
	uint8_t		adu_fault_code;

	uint8_t		train_num_03;
	uint8_t		train_num_02;
	uint8_t		train_num_01;

	uint8_t		board_memory_check;
	uint8_t		board_fw_crc_check;
	uint8_t		adu_psu_status;

	uint8_t		spare121;
	uint8_t		spare122;
	uint8_t		spare123;
	uint8_t		spare124;
	uint8_t		spare125;
	uint8_t		spare126;
	uint8_t		spare127;
	uint8_t		spare128;
	uint8_t		spare129;
	uint8_t		spare130;
	uint8_t		spare131;
	uint8_t		spare132;
	uint8_t		spare133;
	uint8_t		spare134;
	uint8_t		spare135;
	uint8_t		spare136;
	uint8_t		spare137;
	uint8_t		spare138;
	uint8_t		spare139;
	uint8_t		spare140;
	uint8_t		spare141;
	uint8_t		spare142;
	uint8_t		spare143;
	
	uint32_t	crc;
}__attribute__((packed)) Always_log;

typedef struct
{
	uint8_t		event_ok:1;
	uint8_t		spare_01:1;
	uint8_t		spare_02:1;
	uint8_t		spare_03:1;
	uint8_t		always_ok:1;
	uint8_t		spare_05:1;
	uint8_t		spare_06:1;
	uint8_t		spare_07:1;
}log_save;

typedef struct
{
 	uint16_t	len;
	uint8_t		seq;
	uint8_t		dst;
	uint8_t		type;
	uint8_t		loc;
	
	uint8_t		spare06;
	
	log_save	log_save_status;
	uint8_t		save_event_code;
	uint8_t		always_log_seq;

	uint8_t		spare10;
	uint8_t		spare11;

	uint32_t	crc;
}__attribute__((packed)) log_ack;

/* USER CODE END Public typedef */

/* USER CODE BEGIN Public Variables */

/* USER CODE END Public Variables */

/* USER CODE BEGIN Public Prototypes */

/* USER CODE END Public Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __BOARD_H__ */
