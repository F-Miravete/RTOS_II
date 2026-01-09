/*
 * task_fsm.h
 *
 *  Created on: Nov 11, 2023
 *      Author: santiagobualo
 */

#ifndef TASK_INC_TASK_FSM_H_
#define TASK_INC_TASK_FSM_H_

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "driver.h"
#include "ao_led.h"
#include "mem_management.h"

struct fsm_s
{
	QueueHandle_t  fsm_hqueue;
	ao_led_t * green_led_hqueue;
	ao_led_t * red_led_hqueue;
	queue_mem_struct *fsm_mem_queue;
	queue_mem_struct *red_led_mem_queue;
	queue_mem_struct *green_led_mem_queue;

};



#define FSM_QUEUE_SIZE 5
#define FSM_QUEUE_DATA_LENGTH (sizeof(fsm_eventos))

#define TASK_FSM_PERIOD_MS_ (100)

typedef struct fsm_s fsm_t;

/*Listado de Eventos*/
typedef enum {
  BUTTON_PRESSED,
  BUTTON_RELEASE,
  TIMEOUT,
  FIN_TABLA
} fsm_eventos;

/*Listado de Estados*/
typedef enum {
  IDDLE,
  SHORT_BUTTON,
  LONG_BUTTON_1ST,
  LONG_BUTTON_2ND,
  LONG_BUTTON_3RD,
  LOCKED,
  END_TABLE
} fsm_estados;

void task_fsm(void* argument);
fsm_estados fsm_button_pressed_action(fsm_estados  current_state);
fsm_estados fsm_button_released_action(fsm_estados  current_state);
fsm_estados fsm_timeout_action(fsm_estados current_state);

BaseType_t get_from_memory(queue_mem_struct* hao, fsm_eventos * destination);
BaseType_t add_to_memory(queue_mem_struct * hao,fsm_eventos * evento);


#endif /* TASK_INC_TASK_FSM_H_ */
