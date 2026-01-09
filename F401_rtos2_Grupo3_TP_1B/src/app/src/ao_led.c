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
 * @file   : ao_led.c
 * @date   : Feb 17, 2023
 * @author : Sebastian Bedin <sebabedin@gmail.com>
 * @version	v1.0.0
 */

/********************** inclusions *******************************************/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "driver.h"
#include "ao_led.h"

/********************** macros and definitions *******************************/

#define QUEUE_LENGTH_            (5)
#define QUEUE_ITEM_SIZE_         (sizeof(event_t_))

/********************** internal data declaration ****************************/

typedef struct
{
  bool state;
} event_t_;

/********************** internal functions declaration ***********************/


/********************** internal data definition *****************************/

/********************** external data definition *****************************/

/********************** internal functions definition ************************/

void green_led_state_callback_(ao_led_t* hao, bool state);
void red_led_state_callback_(ao_led_t* hao, bool state);

static void task_green_led(void* argument)
{
  ao_led_t* hao = (ao_led_t*)argument;
  while(true)
  {
    event_t_ event;
    if(pdPASS == xQueueReceive(hao->hqueue, &event, portMAX_DELAY))
    {
      ELOG("ao, led:%d", event.state);
      eboard_led_red(event.state);
      hao->callback(hao, event.state);
    }
    if (uxQueueMessagesWaiting(hao->hqueue) == 0){
		//Queue is empty
		vTaskDelete(NULL);//Me auto elimino
	}
  }
}

static void task_red_led(void* argument)
{
  ao_led_t* hao = (ao_led_t*)argument;
  while(true)
  {
    event_t_ event;
    if(pdPASS == xQueueReceive(hao->hqueue, &event, portMAX_DELAY))
    {
      ELOG("ao, led:%d", event.state);
      eboard_led_red(event.state);
      hao->callback(hao, event.state);
    }
    if (uxQueueMessagesWaiting(hao->hqueue) == 0){
    	//Queue is empty
    	vTaskDelete(NULL);//Me auto elimino
    }

  }
}

/********************** external functions definition ************************/

bool ao_led_send(ao_led_t* hao, bool state,ao_led_color_s color)
{
  event_t_ event;
  event.state = state;
  if (uxQueueMessagesWaiting(hao->hqueue) == 0){
      	//Queue is empty -> inicializo el OA
	  switch (color) {
		case ROJO:
			ao_red_led_init(hao);
			break;
		case VERDE:
			ao_green_led_init(hao);
			break;
	}

      }
  return (pdPASS == xQueueSend(hao->hqueue, (void*)&event, 0));
}

void ao_green_led_init(ao_led_t* hao)
{
  eboard_led_red(false);
  eboard_led_green(false);
  eboard_led_blue(false);

  hao->callback = green_led_state_callback_;

  hao->hqueue = xQueueCreate(QUEUE_LENGTH_, QUEUE_ITEM_SIZE_);
  while(NULL == hao->hqueue)
  {
    // error
  }

  BaseType_t status;
  status = xTaskCreate(task_green_led, "task_ao_led", 128, (void* const)hao, tskIDLE_PRIORITY, NULL);
  while (pdPASS != status)
  {
    // error
  }
}

void ao_red_led_init(ao_led_t* hao)
{
  eboard_led_red(false);
  eboard_led_green(false);
  eboard_led_blue(false);

  hao->callback = red_led_state_callback_;

  hao->hqueue = xQueueCreate(QUEUE_LENGTH_, QUEUE_ITEM_SIZE_);
  while(NULL == hao->hqueue)
  {
    // error
  }

  BaseType_t status;
  status = xTaskCreate(task_red_led, "task_red_ao_led", 128, (void* const)hao, tskIDLE_PRIORITY, NULL);
  while (pdPASS != status)
  {
    // error
  }
}

/********************** end of file ******************************************/
