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
#include <task_sys.h>

#include "driver.h"
#include "task_button.h"
#include "ao_led.h"
#include "task_timer.h"

/********************** macros and definitions *******************************/

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/

sys_t sys;
ao_led_t ao_led_verde;
ao_led_t ao_led_rojo;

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

	  sys.sys_hqueue = xQueueCreate(sys_QUEUE_SIZE, sys_QUEUE_DATA_LENGTH);
	  sys.green_led_hqueue = &ao_led_verde;
	  sys.red_led_hqueue = &ao_led_rojo;

  }
  // tasks

  ao_green_led_init((sys.green_led_hqueue)); //Inicializo led verde
  ao_red_led_init((sys.red_led_hqueue)); //Inicializo led rojo
  {
    BaseType_t status;
    status = xTaskCreate(task_button, "task_button", 128, (void *)&sys , tskIDLE_PRIORITY, NULL);	//El boton se va a comunicar con la sys
    while (pdPASS != status)
    {
      // error
    }

    status = xTaskCreate(task_sys, "task_sys", 128, (void *)&sys, tskIDLE_PRIORITY, NULL);
	while (pdPASS != status)
	{
	  // error
	}

	status = xTaskCreate(task_timer, "task_timer", 128, (void *)&sys, tskIDLE_PRIORITY, NULL);
		while (pdPASS != status)
		{
		  // error
		}

    ELOG("tasks init");
  }

  ELOG("app init");
}

/********************** end of file ******************************************/
