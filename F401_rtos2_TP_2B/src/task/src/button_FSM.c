/*
 * button_FSM.c
 *
 *  Created on: Dec 2, 2023
 *      Author: z002m07j
 */

#include "driver.h"
#include "ao_led.h"
#include "button_FSM.h"
#include "app.h"

#define TASK_PERIOD_MS_    (1000)
#define BUTTON_DEBOUNCE_TIME_MS	100
#define BUTTON_SHORT_TIME_MS	2000
#define BUTTON_LONG_TIME_MS		8000

ev_button_t currentStateButton;

TickType_t xLastTime;

event_t_ *p_event = NULL;

void button_FSM_init()
{
	currentStateButton = RELEASED_BUTTON;
}


void button_FSM_update(void* argument)
{
	ao_led_t* pArg = (ao_led_t*)argument;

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
				if(NULL == (p_event = pvPortMalloc(sizeof(p_event))))
				{
					//Error malloc
					ELOG("ERROR - Malloc");
					break;
				}
				p_event->event = EV_SHORT_BUTTON;
				p_event->count = 1;
				if(pdPASS != xQueueSend(pArg->hqueue_ao_led_G, &p_event, 0))
				{
					ELOG("ERROR - FULL QUEUE");
					break;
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
				if(NULL == (p_event = pvPortMalloc(sizeof(p_event))))
				{
					//Error malloc
					ELOG("ERROR - Malloc");
					break;
				}
				p_event->event = EV_LONG_BUTTON;
				p_event->count = 1;
				if(pdPASS != xQueueSend(pArg->hqueue_ao_led_R, &p_event, 0))
				{
					ELOG("ERROR - FULL QUEUE");
					break;
				}
			}
			else if((xTaskGetTickCount() - xLastTime) >= BUTTON_LONG_TIME_MS)
			{
				currentStateButton = LOCKED_BUTTON_ON;
				ELOG("LOCKED BUTTON ON DETECTED !!!");
				if(NULL == (p_event = pvPortMalloc(sizeof(p_event))))
				{
					//Error malloc
					ELOG("ERROR - Malloc");
				}
				p_event->event = EV_LOCKED_BUTTON_ON;
				p_event->count = 2;
				if(pdPASS != xQueueSend(pArg->hqueue_ao_led_G, &p_event, 0))
				{
					ELOG("ERROR - FULL QUEUE");
					break;
				}
				if(pdPASS != xQueueSend(pArg->hqueue_ao_led_R, &p_event, 0))
				{
					ELOG("ERROR - FULL QUEUE");
					break;
				}
			}
		break;

		case LOCKED_BUTTON_ON:
			if(eboard_switch())
			{
				currentStateButton = RELEASED_BUTTON;
				ELOG("LOCKED BUTTON OFF DETECTED !!!");
				if(NULL == (p_event = pvPortMalloc(sizeof(p_event))))
				{
					//Error malloc
					ELOG("ERROR - Malloc");
					break;
				}
				p_event->event = EV_LOCKED_BUTTON_OFF;
				p_event->count = 2;
				if(pdPASS != xQueueSend(pArg->hqueue_ao_led_G, &p_event, 0))
				{
					ELOG("ERROR - FULL QUEUE");
					break;
				}
				if(pdPASS != xQueueSend(pArg->hqueue_ao_led_R, &p_event, 0))
				{
					ELOG("ERROR - FULL QUEUE");
					break;
				}
			}
		break;

		default:
			currentStateButton = RELEASED_BUTTON;
		break;
	}
}

