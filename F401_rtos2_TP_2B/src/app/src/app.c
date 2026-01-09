/*
 * Copyright (c) 2023 Sebastian Bedin <sebabedin@gmail.com>.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from
 *    this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
 * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 *
 * @file   : app.c
 * @date   : Feb 17, 2023
 * @author : Sebastian Bedin <sebabedin@gmail.com>
 * @version	v1.0.0
 */

/********************** inclusions *******************************************/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "driver.h"
#include "task_button.h"
#include "ao_led.h"
#include "app.h"

/********************** macros and definitions *******************************/
#define QUEUE_LENGTH_       (5)
#define STACK_SIZE         	(50)

/********************** internal data declaration ****************************/
static ao_led_t ptr_param_task_button;
static ao_led_t ptr_param_task_led_green;
static ao_led_t ptr_param_task_led_red;

/* The variable used to hold the queue's data structure. */
static StaticQueue_t xStaticQueueG;
static StaticQueue_t xStaticQueueR;

/* The array to use as the queue's storage area.  This must be at least
uxQueueLength * uxItemSize bytes. */
static uint8_t ucQueueStorageArea_G[ QUEUE_LENGTH_ * 4 ];
static uint8_t ucQueueStorageArea_R[ QUEUE_LENGTH_ * 4 ];

/* Buffer that the task being created will use as its stack.  Note this is
   an array of StackType_t variables.  The size of StackType_t is dependent on
   the RTOS port. */
static StackType_t xStack_button[ STACK_SIZE ];
static StackType_t xStack_led_G[ STACK_SIZE ];
static StackType_t xStack_led_R[ STACK_SIZE ];

/* Structure that will hold the TCB of the task being created. */
static StaticTask_t xTaskBufferButton;
static StaticTask_t xTaskBufferLedG;
static StaticTask_t xTaskBufferLedR;

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/

/********************** external data definition *****************************/

/********************** internal functions definition ************************/

/********************** external functions definition ************************/

void app_init(void)
{
  // drivers
  {
    eboard_init();
    ELOG("drivers init");
  }

  // queues

    event_t_ *ptr;
	QueueHandle_t hauxG = xQueueCreateStatic(QUEUE_LENGTH_, sizeof(ptr), ucQueueStorageArea_G, &xStaticQueueG);
	while(NULL == hauxG)
	{
	  // error
	}
	QueueHandle_t hauxR = xQueueCreateStatic(QUEUE_LENGTH_, sizeof(ptr), ucQueueStorageArea_R, &xStaticQueueR);
	while(NULL == hauxR)
	{
	  // error
	}

  // tasks
	TaskHandle_t status;
	// Task Button
	ptr_param_task_button.hqueue_ao_led_G = hauxG;
	ptr_param_task_button.hqueue_ao_led_R = hauxR;
    status = xTaskCreateStatic(task_button,
    						   "task_button",
							   STACK_SIZE,
							   &ptr_param_task_button,
							   tskIDLE_PRIORITY,
							   xStack_button,
							   &xTaskBufferButton);
    while (NULL == status)
    {
      // error
    }

	// Task Led Green
    ptr_param_task_led_green.hqueue_ao_led_G = hauxG;
    ptr_param_task_led_green.hqueue_ao_led_R = NULL;
    status = xTaskCreateStatic(task_led_green,
    						   "task_led_green",
							   STACK_SIZE,
							   &ptr_param_task_led_green,
							   tskIDLE_PRIORITY + 1,
							   xStack_led_G,
							   &xTaskBufferLedG);
    while (NULL == status)
    {
      // error
    }

	// Task Led Red
    ptr_param_task_led_red.hqueue_ao_led_R = hauxR;
    ptr_param_task_led_red.hqueue_ao_led_G = NULL;
    status = xTaskCreateStatic(task_led_red,
    		                   "task_led_red",
							   STACK_SIZE,
							   &ptr_param_task_led_red,
							   tskIDLE_PRIORITY + 1,
							   xStack_led_R,
							   &xTaskBufferLedR);
    while (NULL == status)
    {
      // error
    }

    ELOG("tasks init");

  ELOG("app init");

}

/********************** end of file ******************************************/
