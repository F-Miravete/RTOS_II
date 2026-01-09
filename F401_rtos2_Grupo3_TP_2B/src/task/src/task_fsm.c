/*
 * task_fsm.c
 *
 *  Created on: Nov 11, 2023
 *      Author: santiagobualo
 */


#include "task_fsm.h"

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "driver.h"
#include "ao_led.h"
#include "mem_management.h"


/********************** external functions definition ************************/

fsm_estados current_state = IDDLE;
fsm_estados prev_state = IDDLE;

void task_fsm(void* argument)
{

	fsm_t * hao = (fsm_t*)argument;
		while(true)
		{
			 fsm_eventos event;
			    //if(pdPASS == get_from_memory(hao->fsm_mem_queue,&event)) //xQueueReceive(hao->fsm_hqueue, &event, portMAX_DELAY))
			 if(pdPASS == get_from_muy_memory_block(FSM_MEMORY,&event))
			 {
					  switch (event) {
						case BUTTON_PRESSED:{
							prev_state = current_state;
							current_state = fsm_button_pressed_action(prev_state);
							if (prev_state == LOCKED){
								ao_led_send(hao->red_led_hqueue,1,RED_LED);
								ao_led_send(hao->green_led_hqueue,1,GREEN_LED);
							}
							break;
						}
						case BUTTON_RELEASE:{
							prev_state = current_state;
							current_state = fsm_button_released_action(prev_state);
							if (prev_state == SHORT_BUTTON){
								ao_led_send(hao->green_led_hqueue,1,GREEN_LED);
							}else if (prev_state == LONG_BUTTON_1ST || prev_state == LONG_BUTTON_2ND || prev_state == LONG_BUTTON_3RD){
								ao_led_send(hao->red_led_hqueue,1,RED_LED);
							}else if (prev_state == LOCKED){
								ao_led_send(hao->red_led_hqueue,0,RED_LED);
								ao_led_send(hao->green_led_hqueue,0,GREEN_LED);
							}


							break;
						}
						case TIMEOUT:{
							prev_state = current_state;
							current_state = fsm_timeout_action(prev_state);

							if (current_state == LOCKED) {
							//ACA ENVIO PARA PRENDER LEDs
							}
						}
						default:
							break;
					}
			    }
			vTaskDelay((TickType_t)(TASK_FSM_PERIOD_MS_ / portTICK_PERIOD_MS));
		}
}


fsm_estados fsm_button_pressed_action(fsm_estados current_state){

	fsm_estados newState = FIN_TABLA;

	switch(current_state){

		case IDDLE:{
			newState = SHORT_BUTTON;
			break;
		}
		case SHORT_BUTTON:{
				newState = SHORT_BUTTON;
				break;
			}
		case LONG_BUTTON_1ST:{
				newState = LONG_BUTTON_1ST;
				break;
			}
		case LONG_BUTTON_2ND:{
				newState = LONG_BUTTON_2ND;
				break;
			}
		case LONG_BUTTON_3RD:{
			newState = LONG_BUTTON_3RD;
			break;
					}
		case LOCKED:{
				newState = LOCKED;
				break;
			}

		default:{
			newState = FIN_TABLA;
			break;
			}

		}
	return newState;
}


fsm_estados fsm_button_released_action(fsm_estados current_state){

	return IDDLE;	//Siempre se pasa al mismo estado
}

fsm_estados fsm_timeout_action(fsm_estados current_state){

	fsm_estados newState = FIN_TABLA;

	switch(current_state){

		case SHORT_BUTTON:{
				newState = LONG_BUTTON_1ST;
				break;
			}
		case LONG_BUTTON_1ST:{
				newState = LONG_BUTTON_2ND;
				break;
			}
		case LONG_BUTTON_2ND:{
				newState = LONG_BUTTON_3RD;
				break;
			}
		case LONG_BUTTON_3RD:{
						newState = LOCKED;
						break;
					}
		case LOCKED:{
				newState = LOCKED;
				break;
			}

		default:{
			newState = FIN_TABLA;
			break;
			}

		}
	return newState;
}

BaseType_t add_to_memory(queue_mem_struct * hao,fsm_eventos * evento){
	BaseType_t ThereIsData = 0;
	if (hao->sizeOfMem >0 ){	//Si la fila no esta llena
	fsm_eventos * queuePtr = (fsm_eventos *)hao->currentpositionptr;
	*queuePtr = *evento;
	hao->currentpositionptr = hao->currentpositionptr + hao->sizeOfObject;
	ThereIsData=pdPASS;
	}

return ThereIsData;
}
BaseType_t get_from_memory(queue_mem_struct* hao, fsm_eventos * destination){

	BaseType_t ThereIsData = 0;
	if (hao->sizeOfMem< FSM_QUEUE_DATA_LENGTH * FSM_QUEUE_SIZE){ //Si la fila no está vacía
		destination = (fsm_eventos *)hao->currentpositionptr;
		hao->currentpositionptr = hao->currentpositionptr - hao->sizeOfObject;
		ThereIsData=pdPASS;
	}
return ThereIsData;
}
