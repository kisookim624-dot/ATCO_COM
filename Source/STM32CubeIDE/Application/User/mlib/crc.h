/*
 * crc.h
 *
 *  Created on: 2022. 12. 2.
 *      Author: user
 */

#ifndef APPLICATION_USER_MLIB_CRC_H_
#define APPLICATION_USER_MLIB_CRC_H_
#include "main.h"


#define POLYNOMIAL_32_CSIN	0x654D1DB7	/* x32?+ x30?+ x29?+ x26?+ x24?+ x22?+ x19+ x18?+ x16?+ x12?+ x11?+ x10?+ x8?+ x7?+ x5?+ x4?+ x2?+ x1?+ 1 */

unsigned int set_crc32_init_value(unsigned int start);
unsigned int update_crc(unsigned int crc_accum, unsigned char *data_blk_ptr, unsigned int data_blk_size);

/* function declarations -----------------------------------------------------*/
extern void CRC_Generate_Table32(void);
extern unsigned int Csin_update_crc(unsigned int crc_accum, unsigned char *data_blk_ptr, unsigned int data_blk_size);
extern unsigned int set_crc32_init_value_csin(unsigned int start);

extern uint32_t crc32_init_val_csin;


#endif /* APPLICATION_USER_MLIB_CRC_H_ */
