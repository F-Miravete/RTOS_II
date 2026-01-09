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
#include "task_fsm.h"
#include "ao_led.h"
#include "task_timer.h"
#include "app.h"
#include "mem_management.h"

/********************** macros and definitions *******************************/

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/

fsm_t FSM;
ao_led_t ao_led_verde;
ao_led_t ao_led_rojo;


/* Structure that will hold the TCB of the task being created. */
StaticTask_t xTaskButtonBuffer;
StaticTask_t xTaskFSMBuffer;
StaticTask_t xTaskTimerBuffer;

/* Buffer that the task being created will use as its stack.  Note this is
an array of StackType_t variables.  The size of StackType_t is dependent on
the RTOS port. */
StackType_t xStackButton[ STACK_SIZE ];
StackType_t xStackFSM[ STACK_SIZE ];
StackType_t xStackTimer[ SHORT_STACK_SIZE ];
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

  //Queues
  {

	  FSM.fsm_hqueue = xQueueCreate(FSM_QUEUE_SIZE, FSM_QUEUE_DATA_LENGTH);
	  FSM.green_led_hqueue = &ao_led_verde;
	  FSM.red_led_hqueue = &ao_led_rojo;

	 //FSM.fsm_mem_queue = mem_assing_new_memory_block(FSM_QUEUE_DATA_LENGTH, FSM_QUEUE_SIZE);
	 //FSM.red_led_mem_queue = mem_assing_new_memory_block(LED_QUEUE_DATA_SIZE, LED_QUEUE_LENGTH);
	 //FSM.green_led_mem_queue = mem_assing_new_memory_block(LED_QUEUE_DATA_SIZE, LED_QUEUE_LENGTH);

  }

  //Init Memory
  {
	  mem_management_init(GREEN_LED,LED_QUEUE_DATA_SIZE, LED_QUEUE_LENGTH);
	  mem_management_init(RED_LED,LED_QUEUE_DATA_SIZE, LED_QUEUE_LENGTH);
	  mem_management_init(FSM_MEMORY,FSM_QUEUE_DATA_LENGTH, FSM_QUEUE_SIZE);
  }
  // tasks
  {
    TaskHandle_t status;
    //status = xTaskCreate(task_button, "task_button", 128, (void *)&FSM , tskIDLE_PRIORITY, NULL);	//El boton se va a comunicar con la fsm
    status = xTaskCreateStatic(task_button, "task_button", STACK_SIZE, (void *)&FSM , tskIDLE_PRIORITY,xStackButton,&xTaskButtonBuffer);	//El boton se va a comunicar con la fsm
    while (NULL != status)
    {
      // error
    }

    status = xTaskCreateStatic(task_fsm, "task_fsm", STACK_SIZE, (void *)&FSM, tskIDLE_PRIORITY, xStackFSM,&xTaskFSMBuffer);
	while (NULL != status)
	{
	  // error
	}

	status = xTaskCreateStatic(task_timer, "task_timer", SHORT_STACK_SIZE, (void *)&FSM, tskIDLE_PRIORITY, xStackTimer,&xTaskTimerBuffer);
		while (NULL != status)
		{
		  // error
		}

    ELOG("tasks init");
  }

  ELOG("app init");
}

/********************** end of file ******************************************/
