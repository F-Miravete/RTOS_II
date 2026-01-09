/*
 * driver_spi.h
 *
 *  Created on: Dec 10, 2023
 *      Author: z002m07j
 */

#ifndef APP_INC_DRIVER_I2S_H_
#define APP_INC_DRIVER_I2S_H_

#include <stdbool.h>

#define RX_BUFFER_SIZE 100
#define TX_BUFFER_SIZE 100

bool I2S_Init(void);
bool getFlagNewData(void);
void I2S_Receive(void);

#endif /* APP_INC_DRIVER_I2S_H_ */
