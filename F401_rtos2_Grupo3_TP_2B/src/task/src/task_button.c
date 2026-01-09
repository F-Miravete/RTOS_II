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
#include "task_fsm.h"
#include "mem_management.h"

/********************** macros and definitions *******************************/

#define TASK_PERIOD_MS_         (200)

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/

static bool led_state_;

/********************** external data definition *****************************/

/********************** internal functions definition ************************/

void green_led_state_callback_(ao_led_t* hao, bool state);
void red_led_state_callback_(ao_led_t* hao, bool state);


/********************** external functions definition ************************/

void task_button(void* argument)
{
  led_state_ = false;

  fsm_t * hao = (fsm_t*)argument;

  fsm_eventos evento_boton = BUTTON_RELEASE;


  ao_green_led_init((hao->green_led_hqueue), green_led_state_callback_); //Inicializo led verde
  ao_red_led_init((hao->red_led_hqueue), red_led_state_callback_); //Inicializo led rojo

  while(true)
  {
    bool switch_state = eboard_switch();
    ELOG("task_button, led:%d", led_state_);
    ELOG("task_button, switch:%d", switch_state);

    if (switch_state){	//Si el boton se presiona envio BUTTON_PRESSED
    	evento_boton = BUTTON_PRESSED;
    	//xQueueSend(hao->fsm_hqueue, &evento_boton, 0);
    	//add_to_memory(hao->fsm_mem_queue,&evento_boton);
    	add_to_my_memory_block(FSM_MEMORY,&evento_boton);
    }
    if (!switch_state && (evento_boton == BUTTON_PRESSED)){
    	evento_boton = BUTTON_RELEASE;
    	//xQueueSend(hao->fsm_hqueue, &evento_boton, 0);
    	//add_to_memory(hao->fsm_mem_queue,&evento_boton);
    	add_to_my_memory_block(FSM_MEMORY,&evento_boton);
    }

    ELOG("task_button, send");

    vTaskDelay((TickType_t)(TASK_PERIOD_MS_ / portTICK_PERIOD_MS));
  }
}

void green_led_state_callback_(ao_led_t* hao, bool state){
  led_state_ = state;
  ELOG("callback, led:%d", led_state_);
}


void red_led_state_callback_(ao_led_t* hao, bool state)
{
  led_state_ = state;
  ELOG("callback, led:%d", led_state_);
}



/********************** end of file ******************************************/
