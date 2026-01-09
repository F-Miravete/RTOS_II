/*
 * app.c
 *
 *  Created on: Dec 2, 2023
 *      Author: fert2
 */


#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <main.h>

/* Scheduler includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

//#include "driver.h"
#include "driver_uart.h"

/********************** macros and definitions *******************************/

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/

/********************** external data definition *****************************/

/********************** internal functions definition ************************/

/********************** external functions definition ************************/

#define UART_BUFFER_LEN 6
#define TIME_DEBOUNCE_PERIOD 1000

UART_HandleTypeDef huart2_app;
//extern UART_HandleTypeDef huart2;

static uint8_t buffer_uart1[UART_BUFFER_LEN];

uart_os_descriptor descr_uart1;

static uint8_t read_buf[UART_BUFFER_LEN];


void task_app(void *argument)
{
	uart_os_init(&descr_uart1, &huart2_app, buffer_uart1, UART_BUFFER_LEN);
	int a = 0;

	while(1)
	{
		vTaskDelay((TickType_t)(TIME_DEBOUNCE_PERIOD / portTICK_PERIOD_MS));
		if (uart_os_read(&descr_uart1, read_buf, 8) != 0)
		{
			a++;
			//procesar lo que llego
		}
	}
}

void app_init(void)
{
  // drivers
  {
    //eboard_init();
    //ELOG("drivers init");
  }

  // tasks
  {
    BaseType_t status;
    status = xTaskCreate(task_app, "task_app", 128, NULL, tskIDLE_PRIORITY, NULL);
    while (pdPASS != status)
    {
      // error
    }
    //ELOG("tasks init");
  }

  //ELOG("app init");
}

/********************** end of file ******************************************/
