/*
 * task_sys.h
 *
 *  Created on: Nov 11, 2023
 *      Author: santiagobualo
 */

#ifndef TASK_INC_TASK_SYS_H_
#define TASK_INC_TASK_SYS_H_

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "driver.h"
#include "ao_led.h"

struct sys_s
{
	QueueHandle_t  sys_hqueue;
	ao_led_t * green_led_hqueue;
	ao_led_t * red_led_hqueue;

};



#define sys_QUEUE_SIZE 5
#define sys_QUEUE_DATA_LENGTH (sizeof(sys_eventos))

#define TASK_sys_PERIOD_MS_ (100)

typedef struct sys_s sys_t;

/*Listado de Eventos*/
typedef enum {
  BUTTON_PRESSED,
  BUTTON_RELEASE,
  TIMEOUT,
  FIN_TABLA
} sys_eventos;

/*Listado de Estados*/
typedef enum {
  IDDLE,
  SHORT_BUTTON,
  LONG_BUTTON_1ST,
  LONG_BUTTON_2ND,
  LONG_BUTTON_3RD,
  LOCKED,
  END_TABLE
} sys_estados;

void task_sys(void* argument);
sys_estados sys_button_pressed_action(sys_estados current_state);
sys_estados sys_button_released_action(sys_estados current_state);
sys_estados sys_timeout_action(sys_estados current_state);

#endif /* TASK_INC_TASK_SYS_H_ */
