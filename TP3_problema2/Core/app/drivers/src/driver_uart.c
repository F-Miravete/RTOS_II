/*
 * driver_uart.c
 *
 *  Created on: Dec 9, 2023
 *      Author: fert2
 */

#include "driver_uart.h"


/**
 * \brief Retrieve pointer to parent structure
 */
#define CONTAINER_OF(ptr, type, field_name) ((type *)(((uint8_t *)ptr) - offsetof(type, field_name)))

static uint8_t rx_data;
extern UART_HandleTypeDef huart2;

// Función de Callback de recepción
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
	uart_os_descriptor *descr = CONTAINER_OF(huart, uart_os_descriptor, huart);

	if (descr->rx_buffer == NULL) {
		eringbuffer_write_byte(&descr->rx, rx_data);
	} else {
		descr->rx_buffer[descr->rx_size++] = rx_data;

		if (descr->rx_size >= descr->rx_length) {
			descr->rx_buffer = NULL;
			xSemaphoreGiveFromISR(&descr->rx_sem, NULL);
		}
	}
	HAL_UART_Receive_IT(huart, &rx_data, 1);		//init reception again
}

int32_t uart_os_init(uart_os_descriptor *descr, UART_HandleTypeDef *huart, uint8_t *rx_buffer, uint16_t rx_buffer_length)
{

	//ASSERT(descr && rx_buffer && rx_buffer_length);
/*
	  descr->huart->Instance = USART2;
	  descr->huart->Init.BaudRate = 115200;
	  descr->huart->Init.WordLength = UART_WORDLENGTH_8B;
	  descr->huart->Init.StopBits = UART_STOPBITS_1;
	  descr->huart->Init.Parity = UART_PARITY_NONE;
	  descr->huart->Init.Mode = UART_MODE_TX_RX;
	  descr->huart->Init.HwFlowCtl = UART_HWCONTROL_NONE;
	  descr->huart->Init.OverSampling = UART_OVERSAMPLING_16;
	  if (HAL_UART_Init((UART_HandleTypeDef*)&descr->huart) != HAL_OK)
	  {
	    //Error_Handler();
	  }
*/
	eringbuffer_init(&descr->rx, rx_buffer, rx_buffer_length);

	vSemaphoreCreateBinary(descr->rx_sem);

	//HAL_UART_Init(huart);

	descr->rx_buffer = NULL;
	descr->rx_size = 0;
	descr->rx_length = 0;

	HAL_UART_Receive_IT(huart, &rx_data, 1);		//init reception
	return 0;
}

int32_t uart_os_read(uart_os_descriptor *descr, uint8_t *buf, uint16_t length)
{
	uint16_t was_read = 0;
	uint32_t timeout = ~0;

	if (eringbuffer_len(&descr->rx) < length) {
		vPortEnterCritical();

		descr->rx_size = 0;
		descr->rx_length = length;
		descr->rx_buffer = buf;

		while (eringbuffer_len(&descr->rx) > 0) {
			eringbuffer_read_byte(&descr->rx, &descr->rx_buffer[descr->rx_size++]);
		}

		vPortExitCritical();

		if (xSemaphoreTake(descr->rx_sem, timeout) != 0) {
			return -1;
		}
	} else {
		while (was_read < length) {
			eringbuffer_read_byte(&descr->rx, &buf[was_read++]);
		}
	}
	return (int32_t) length;
}

int32_t uart_os_write(uart_os_descriptor *descr, uint8_t *buf, uint16_t length)
{
	return HAL_UART_Transmit_IT(descr->huart, buf, length);
}
