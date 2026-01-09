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
#include <task_sys.h>

#include "driver.h"
#include "ao_led.h"
#include "cmsis_os.h"

uint8_t timerHasPassed = 0;

//xTimerHandle timerHndl2Sec;

static void vTimerCallback1SecExpired(xTimerHandle pxTimer) {

	timerHasPassed = 1;

}


void task_timer(void* argument)
{

	sys_eventos evento_timeout = TIMEOUT;

//	timerHndl2Sec = xTimerCreate(
//	      "timer1Sec", /* name */
//	      pdMS_TO_TICKS(2000), /* period/time */
//	      pdTRUE, /* auto reload */
//	      (void*)0, /* timer ID */
//	      vTimerCallback1SecExpired); /* callback */
//	if (timerHndl2Sec==NULL) {
//	  for(;;); /* failure! */
//	}

	sys_t * hao = (sys_t*)argument;
		while(true)
		{ //La tarea duerme x 2 segundos y desp tira el timeout
			vTaskDelay((TickType_t)(TASK_TIMER_PERIOD_MS_ / portTICK_PERIOD_MS));
			xQueueSend(hao->sys_hqueue, &evento_timeout, 0);
		}
}


