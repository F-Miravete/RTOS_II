/*
 * driver_SPI.h
 *
 *  Created on: Dec 8, 2023
 *      Author: z002m07j
 */

#ifndef APP_INC_DRIVER_SPI_H_
#define APP_INC_DRIVER_SPI_H_

#define RX_BUFFER_SIZE 1024

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/********************** external functions declaration ***********************/
void driverSPI_error_callback(void);

void driverSPI_init(void);

size_t drverSPI_readMemory(uint8_t *command, size_t size);

void driverSPI_tx_tick();

bool driverSPI_rx_end(void);

void driverSPI_rx_buffer();

#endif /* APP_INC_DRIVER_SPI_H_ */
