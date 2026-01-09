/*
 * driver_spi.c
 *
 *  Created on: Dec 10, 2023
 *      Author: z002m07j
 */

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include "main.h"
#include "port.h"
#include "string.h"
#include "driver_i2s.h"

bufferRX_t h_bufferRX;
bufferTX_t h_bufferTX;

bool bufferRX_Init(void)
{
  h_bufferRX.busy = false;
  h_bufferRX.len = 0;
  h_bufferRX.newdata = false;
  if(portI2S2_Init())
  {
	portI2S_Receive(&h_bufferRX.buffer, RX_BUFFER_SIZE);
	return true;
  }
  else return false;
}

bool bufferTX_Init(void)
{
  h_bufferTX.busy = false;
  h_bufferTX.len = 0;
  if(portI2S3_Init())
	  return true;
  else return false;
}

bool bufferRX_GetFlagNewData()
{
  if(h_bufferRX.newdata)
  {
	h_bufferRX.newdata = false;
	return true;
  }
  else return false;
}

void bufferRX_SetFlagNewData()
{
  h_bufferRX.newdata = true;
}

bool bufferRX_Read(uint32_t *pData, uint16_t len)
{
  if(!h_bufferRX.busy && pData != NULL && len <= RX_BUFFER_SIZE)
  {
	h_bufferRX.busy = true;
	memcpy(pData, &h_bufferRX.buffer, (size_t)len);
	h_bufferRX.busy = false;
	portI2S_Receive(&h_bufferRX.buffer, len);
	return true;
  }
  else return false;
}

bool bufferTX_Write(uint32_t *pData, uint16_t len)
{
  if(!h_bufferTX.busy && pData != NULL && len <= TX_BUFFER_SIZE)
  {
	h_bufferTX.busy = true;
	memcpy(&h_bufferTX.buffer , pData, (size_t)len);
	portI2S_Transmit(h_bufferTX.buffer, len);
	h_bufferTX.busy = false;
	return true;
  }
  else return false;
}



