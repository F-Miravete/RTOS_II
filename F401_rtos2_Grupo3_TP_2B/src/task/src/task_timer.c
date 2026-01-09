/*
 * task_timer.c
 *
 *  Created on: Nov 12, 2023
 *      Author: santiagobualo
 */

#include "task_timer.h"

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "driver.h"
#include "ao_led.h"
#include "task_fsm.h"
#include "cmsis_os.h"

uint8_t timerHasPassed = 0;

//xTimerHandle timerHndl2Sec;

static void vTimerCallback1SecExpired(xTimerHandle pxTimer) {

	timerHasPassed = 1;

}


void task_timer(void* argument)
{

	fsm_eventos evento_timeout = TIMEOUT;

//	timerHndl2Sec = xTimerCreate(
//	      "timer1Sec", /* name */
//	      pdMS_TO_TICKS(2000), /* period/time */
//	      pdTRUE, /* auto reload */
//	      (void*)0, /* timer ID */
//	      vTimerCallback1SecExpired); /* callback */
//	if (timerHndl2Sec==NULL) {
//	  for(;;); /* failure! */
//	}

	fsm_t * hao = (fsm_t*)argument;
		while(true)
		{ //La tarea duerme x 2 segundos y desp tira el timeout
			vTaskDelay((TickType_t)(TASK_TIMER_PERIOD_MS_ / portTICK_PERIOD_MS));
			xQueueSend(hao->fsm_hqueue, &evento_timeout, 0);
			add_to_memory(hao->fsm_mem_queue,&evento_timeout);
		}
}


