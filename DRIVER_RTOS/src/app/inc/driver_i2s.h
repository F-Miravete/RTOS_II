/*
 * driver_spi.h
 *
 *  Created on: Dec 10, 2023
 *      Author: z002m07j
 */

#ifndef APP_INC_DRIVER_I2S_H_
#define APP_INC_DRIVER_I2S_H_

#define RX_BUFFER_SIZE 100
#define TX_BUFFER_SIZE 100

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct
{
  uint32_t buffer[RX_BUFFER_SIZE];
  uint16_t len;
  bool busy;
  bool newdata;
} bufferRX_t;

typedef struct
{
  uint32_t buffer[TX_BUFFER_SIZE];
  uint16_t len;
  bool busy;
} bufferTX_t;

bool bufferTX_Init(void);

bool bufferRX_Init(void);

bool bufferTX_Write(uint32_t *pData, uint16_t len);

bool bufferRX_Read(uint32_t *pData, uint16_t len);

bool bufferRX_GetFlagNewData();

void bufferRX_SetFlagNewData();

#endif /* APP_INC_DRIVER_I2S_H_ */
