/*
 * driver_uart.h
 *
 *  Created on: Dec 9, 2023
 *      Author: fert2
 */

#ifndef APP_DRIVERS_INC_DRIVER_UART_H_
#define APP_DRIVERS_INC_DRIVER_UART_H_

#include "eringbuffer.h"
#include "stm32f4xx_hal.h"

/* Scheduler includes. */
#include "FreeRTOS.h"
//#include "task.h"
//#include "queue.h"
#include "semphr.h"

/**
 * \addtogroup doc_driver_hal_uart_os
 *
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif


/**
 * \brief Asynchronous UART descriptor structure
 */
typedef struct {
    UART_HandleTypeDef *huart; /**< Pointer to the underlying UART handle */

    eringbuffer_t rx;        /**< Ring buffer for receiving data */
    uint8_t *rx_buffer;      /**< Buffer for receiving data */
    uint16_t rx_size;         /**< Current size of received data */
    uint16_t rx_length;       /**< Expected length of data to receive */

    SemaphoreHandle_t rx_sem; /**< Semaphore for signaling data reception completion */
} uart_os_descriptor;

/**
 * \brief Initializes the asynchronous UART descriptor
 * \param descr Pointer to the UART descriptor structure
 * \param huart Pointer to the UART handle
 * \param rx_buffer Pointer to the receive buffer
 * \param rx_buffer_length Length of the receive buffer
 * \return 0 if successful, -1 otherwise
 */
int32_t uart_os_init(uart_os_descriptor *descr, UART_HandleTypeDef *huart, uint8_t *rx_buffer, uint16_t rx_buffer_length);

/**
 * \brief Reads data from the UART descriptor
 * \param descr Pointer to the UART descriptor structure
 * \param buf Pointer to the buffer to store the read data
 * \param length Number of bytes to read
 * \return Number of bytes actually read, or -1 on error
 */
int32_t uart_os_read(uart_os_descriptor *descr, uint8_t *buf, uint16_t length);

/**
 * \brief Writes data to the UART descriptor
 * \param descr Pointer to the UART descriptor structure
 * \param buf Pointer to the buffer containing the data to write
 * \param length Number of bytes to write
 * \return Number of bytes actually written, or -1 on error
 */
int32_t uart_os_write(uart_os_descriptor *descr, uint8_t *buf, uint16_t length);

/* FUNCIONES A DEFINIR
int32_t uart_os_deinit(uart_os_descriptor *descr);

int32_t uart_os_set_flow_control();

int32_t uart_os_set_baud_rate();

int32_t uart_os_set_data_order();

int32_t uart_os_set_mode();

int32_t uart_os_set_parity();

int32_t uart_os_set_stopbits();

int32_t uart_os_set_character_size();

int32_t uart_os_flush_rx_buffer(uart_os_descriptor *descr);
*/



#endif /* APP_DRIVERS_INC_DRIVER_UART_H_ */
