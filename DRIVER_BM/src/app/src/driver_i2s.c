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
#include "string.h"
#include "driver_i2s.h"

uint32_t buffer[RX_BUFFER_SIZE];
uint16_t len;
bool FlagNewData;

extern I2S_HandleTypeDef hi2s2;

bool I2S_Init(void)
{
  FlagNewData = false;
  len = RX_BUFFER_SIZE;
  HAL_NVIC_EnableIRQ(SPI2_IRQn);
  HAL_StatusTypeDef statusInitI2S;
  statusInitI2S = HAL_I2S_Receive_IT(&hi2s2, buffer, len);
  switch(statusInitI2S)
  {
	  case HAL_OK:
	  // OK
	  return true;
	  break;
	  case HAL_ERROR:
	  // Error
	  break;
	  case HAL_BUSY:
	  // Busy
	  break;
	  case HAL_TIMEOUT:
	  // TimeOut
	  break;
	  default:
	  // Unknow Error
	  break;
  }
}

void HAL_I2S_RxCpltCallback(I2S_HandleTypeDef *hi2s)
{
  FlagNewData = true;
}

bool getFlagNewData(void)
{
  if(FlagNewData)
  {
	FlagNewData = false;
	return true;
  }
  else return false;
}

void I2S_Receive(void)
{
  HAL_I2S_Receive_IT(&hi2s2, (uint16_t *)buffer, len);
}


