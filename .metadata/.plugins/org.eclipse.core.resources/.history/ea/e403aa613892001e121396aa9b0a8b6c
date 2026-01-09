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
 * @file   : task_button.c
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
#include "task_button.h"
#include "app.h"

/********************** macros and definitions *******************************/

#define TASK_PERIOD_MS_    (1000)
#define BUTTON_DEBOUNCE_TIME_MS	100
#define BUTTON_SHORT_TIME_MS	2000
#define BUTTON_LONG_TIME_MS		8000

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/


//static bool led_state_;

/********************** external data definition *****************************/

/********************** internal functions definition ************************/

//void led_state_callback_(ao_led_t* hao, bool state)
//{
//  led_state_ = state;
//  ELOG("callback, led:%d", led_state_);
//}

/********************** external functions definition ************************/

void task_button(void* argument)
{

  ao_led_t* pArg = (ao_led_t*)argument;
  event_t_ event;

  // Init FSM (currentStateButton)
  ev_button_t currentStateButton = RELEASED_BUTTON;
  TickType_t xLastTime;

  while(true)
  {
	switch (currentStateButton)
	{
		case RELEASED_BUTTON:
			if(!eboard_switch())
			{
				currentStateButton = WAIT_DEBOUNCE_TIME_BUTTON;
				xLastTime = xTaskGetTickCount();
			}
		break;

		case WAIT_DEBOUNCE_TIME_BUTTON:
			if(eboard_switch())
			{
				currentStateButton = RELEASED_BUTTON;
				ELOG("FALSE PRESSED BUTTON DETECTED !!!");
			}
			else if((xTaskGetTickCount() - xLastTime) >= BUTTON_DEBOUNCE_TIME_MS)
			{
				currentStateButton = WAIT_SHORT_TIME_BUTTON;
				xLastTime = xTaskGetTickCount();
			}
		break;

		case WAIT_SHORT_TIME_BUTTON:
			if(eboard_switch())
			{
				currentStateButton = RELEASED_BUTTON;
				ELOG("SHORT BUTTON DETECTED !!!");
				event = EV_SHORT_BUTTON;
				if(pdPASS != xQueueSend(pArg->hqueue_ao_led_G, (void*)&event, 0))
				{
					ELOG("ERROR - FULL QUEUE");
				}
			}
			else if((xTaskGetTickCount() - xLastTime) >= BUTTON_SHORT_TIME_MS)
			{
				currentStateButton = WAIT_LONG_TIME_BUTTON;
				xLastTime = xTaskGetTickCount();
			}
		break;

		case WAIT_LONG_TIME_BUTTON:
			if(eboard_switch())
			{
				currentStateButton = RELEASED_BUTTON;
				ELOG("LONG BUTTON DETECTED !!!");
				event = EV_LONG_BUTTON;
				if(pdPASS != xQueueSend(pArg->hqueue_ao_led_R, (void*)&event, 0))
				{
					ELOG("ERROR - FULL QUEUE");
				}
			}
			else if((xTaskGetTickCount() - xLastTime) >= BUTTON_LONG_TIME_MS)
			{
				currentStateButton = LOCKED_BUTTON_ON;
				ELOG("LOCKED BUTTON ON DETECTED !!!");
				event = EV_LOCKED_BUTTON_ON;
				if(pdPASS != xQueueSend(pArg->hqueue_ao_led_G, (void*)&event, 0))
				{
					ELOG("ERROR - FULL QUEUE");
				}
				if(pdPASS != xQueueSend(pArg->hqueue_ao_led_R, (void*)&event, 0))
				{
					ELOG("ERROR - FULL QUEUE");
				}
			}
		break;

		case LOCKED_BUTTON_ON:
			if(eboard_switch())
			{
				currentStateButton = RELEASED_BUTTON;
				ELOG("LOCKED BUTTON OFF DETECTED !!!");
				event = EV_LOCKED_BUTTON_OFF;
				if(pdPASS != xQueueSend(pArg->hqueue_ao_led_G, (void*)&event, 0))
				{
					ELOG("ERROR - FULL QUEUE");
				}
				if(pdPASS != xQueueSend(pArg->hqueue_ao_led_R, (void*)&event, 0))
				{
					ELOG("ERROR - FULL QUEUE");
				}
			}

		break;

		default:
			currentStateButton = RELEASED_BUTTON;
		break;
	}
  }
}

/********************** end of file ******************************************/
