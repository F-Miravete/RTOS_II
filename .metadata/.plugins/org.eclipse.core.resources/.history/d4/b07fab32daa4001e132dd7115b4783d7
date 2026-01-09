/*
 * app.c
 *
 *  Created on: Dec 17, 2023
 *      Author: z002m07j
 */
#include <driver_i2s.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include "main.h"
#include "cmsis_os.h"

/********************** macros and definitions *******************************/

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/

static uint32_t dataIN[RX_BUFFER_SIZE];
//static char msg2[] = "EXIT";

/********************** external data definition *****************************/

/********************** internal functions definition ************************/

static void task_tx_example_(void *argument)
{
  bufferRX_Init();
  //bufferTX_Init();

  while (true)
  {
	if(bufferRX_GetFlagNewData())
	{
	  bufferRX_Read(dataIN, (size_t)RX_BUFFER_SIZE);
	}
    vTaskDelay((TickType_t)((10) / portTICK_PERIOD_MS));
  }
}

/********************** external functions definition ************************/

void app_init(void)
{
  // tasks
  {
    BaseType_t status;

    status = xTaskCreate(task_tx_example_, "task_tx_example", 128, NULL, tskIDLE_PRIORITY, NULL);
    while (pdPASS != status)
    {
      // error
    }
  }
}

/********************** end of file ******************************************/


