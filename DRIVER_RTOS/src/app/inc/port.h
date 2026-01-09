/*
 * port.h
 *
 *  Created on: Dec 10, 2023
 *      Author: z002m07j
 */

#ifndef APP_INC_PORT_H_
#define APP_INC_PORT_H_

typedef struct
{
  I2S_HandleTypeDef hi2s;
  bool              enable;
} hPortI2S_t;

bool portI2S2_Init();

bool portI2S2_DeInit();

bool portI2S3_Init();

bool portI2S3_DeInit();

void portI2S_Transmit(uint32_t *pData, uint16_t len);

void portI2S_Receive(uint32_t *pData, uint16_t len);

#endif /* APP_INC_PORT_H_ */
