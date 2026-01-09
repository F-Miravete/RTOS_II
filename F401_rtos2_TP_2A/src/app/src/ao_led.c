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
#include "app.h"

/********************** macros and definitions *******************************/


/********************** internal data declaration ****************************/


/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/

/********************** external data definition *****************************/

/********************** internal functions definition ************************/

void task_led_green(void* argument)
{
  ao_led_t* hao = (ao_led_t*)argument;
  event_t_ *p_event = NULL;

  while(true)
  {
    if(pdPASS == xQueueReceive(hao->hqueue_ao_led_G, &p_event, portMAX_DELAY))
    {
      switch (p_event->event)
      {
		  case EV_SHORT_BUTTON:
			eboard_ledGreen_toggle();
			ELOG("-- TOGGLE LED VERDE --");
		  break;
		  case EV_LOCKED_BUTTON_ON:
			eboard_led_green(true);
			ELOG("-- ENCIENDE LED VERDE --");
		  break;
		  case EV_LOCKED_BUTTON_OFF:
			eboard_led_green(false);
			ELOG("-- APAGA LED VERDE --");
		  break;
		  default:
			  // Error
			  eboard_led_blue(true);
		  break;
      }
      p_event->count--;
      if(p_event->count <= 0)
    	  vPortFree(p_event);
    }
  }
}


void task_led_red(void* argument)
{
  ao_led_t* hao = (ao_led_t*)argument;
  event_t_ *p_event = NULL;

  while(true)
  {
    if(pdPASS == xQueueReceive(hao->hqueue_ao_led_R, &p_event, portMAX_DELAY))
    {
      switch (p_event->event)
      {
		  case EV_LONG_BUTTON:
			eboard_ledRed_toggle();
			ELOG("-- TOGGLE LED ROJO --");
		  break;
		  case EV_LOCKED_BUTTON_ON:
			eboard_led_red(true);
			ELOG("-- ENCIENDE LED ROJO --");
		  break;
		  case EV_LOCKED_BUTTON_OFF:
			eboard_led_red(false);
			ELOG("-- APAGA LED ROJO --");
		  break;
		  default:
			  // Error
			  eboard_led_blue(true);
		  break;
      }
      p_event->count--;
      if(p_event->count <= 0)
    	  vPortFree(p_event);
    }
  }
}
/********************** external functions definition ************************/



/********************** end of file ******************************************/
