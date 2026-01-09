/*
 * task_timer.h
 *
 *  Created on: Nov 12, 2023
 *      Author: santiagobualo
 */

#ifndef TASK_INC_TASK_TIMER_H_
#define TASK_INC_TASK_TIMER_H_


#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "driver.h"
#include "ao_led.h"

#define TASK_TIMER_PERIOD_MS_ (2000)


void task_timer(void* argument);

#endif /* TASK_INC_TASK_TIMER_H_ */
