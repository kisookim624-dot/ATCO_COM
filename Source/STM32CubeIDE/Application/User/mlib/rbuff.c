/*
 * rbuff.c
 *
 *  Created on: Nov 21, 2022
 *      Author: JW.K
 */


#include "rbuff.h"
#include "spi.h"

void rbuf_put( rbuf_t *rbuf, uint8_t *data, int sz_data){

  if ( MAX_RBUF_DATA_SIZE < sz_data)    sz_data = MAX_RBUF_DATA_SIZE;

  rbuf->item[rbuf->rb_head].sz_data = sz_data;
  memcpy( rbuf->item[rbuf->rb_head].data, data, sizeof( rbuf->item[rbuf->rb_head].data));

  rbuf->rb_head = ( rbuf->rb_head +1) % MAX_RBUF_SIZE;
  if ( rbuf->rb_head == rbuf->rb_tail){
    rbuf->rb_tail = ( rbuf->rb_tail +1) % MAX_RBUF_SIZE;
  }
}

int rbuf_get( rbuf_t *rbuf, uint8_t *buf, int sz_buf){

  if ( rbuf->rb_head == rbuf->rb_tail){
    return 0;
  }

  memset( buf, 0, sz_buf);
  int sz_data = rbuf->item[rbuf->rb_tail].sz_data;
  if ( sz_buf < sz_data)   sz_data= sz_buf;
  memcpy( buf, rbuf->item[rbuf->rb_tail].data, sz_data);

  rbuf->rb_tail = ( rbuf->rb_tail +1) % MAX_RBUF_SIZE;

  return sz_data;
}


int rbuf_isin( rbuf_t *rbuf){

  return rbuf->rb_head != rbuf->rb_tail;
}


void rbuf_init( rbuf_t *rbuf){

  rbuf->rb_head = rbuf->rb_tail = 0;
}
