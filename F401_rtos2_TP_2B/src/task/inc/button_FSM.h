/*
 * button_FSM.h
 *
 *  Created on: Dec 2, 2023
 *      Author: z002m07j
 */

#ifndef TASK_INC_BUTTON_FSM_H_
#define TASK_INC_BUTTON_FSM_H_

typedef enum
{
	RELEASED_BUTTON,
	WAIT_DEBOUNCE_TIME_BUTTON,
	WAIT_SHORT_TIME_BUTTON,
	WAIT_LONG_TIME_BUTTON,
	LOCKED_BUTTON_ON
}ev_button_t;

void button_FSM_init();
void button_FSM_update(void* argument);

#endif /* TASK_INC_BUTTON_FSM_H_ */
