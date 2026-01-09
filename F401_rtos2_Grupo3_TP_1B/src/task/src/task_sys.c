/*
 * task_sys.c
 *
 *  Created on: Nov 11, 2023
 *      Author: santiagobualo
 */


#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <task_sys.h>

#include "driver.h"
#include "ao_led.h"


/********************** external functions definition ************************/

sys_estados current_state = IDDLE;
sys_estados prev_state = IDDLE;

void task_sys(void* argument)
{

	sys_t * hao = (sys_t*)argument;
		while(true)
		{
			 sys_eventos event;
			    if(pdPASS == xQueueReceive(hao->sys_hqueue, &event, portMAX_DELAY))
			    {
					  switch (event) {
						case BUTTON_PRESSED:{
							prev_state = current_state;
							current_state = sys_button_pressed_action(prev_state);
							if (prev_state == LOCKED){
								ao_led_send(hao->red_led_hqueue,1,ROJO);
								ao_led_send(hao->green_led_hqueue,1,VERDE);
							}
							break;
						}
						case BUTTON_RELEASE:{
							prev_state = current_state;
							current_state = sys_button_released_action(prev_state);
							if (prev_state == SHORT_BUTTON){
								ao_led_send(hao->green_led_hqueue,1,VERDE);
							}else if (prev_state == LONG_BUTTON_1ST || prev_state == LONG_BUTTON_2ND || prev_state == LONG_BUTTON_3RD){
								ao_led_send(hao->red_led_hqueue,1,ROJO);
							}else if (prev_state == LOCKED){
								ao_led_send(hao->red_led_hqueue,0,ROJO);
								ao_led_send(hao->green_led_hqueue,0,VERDE);
							}


							break;
						}
						case TIMEOUT:{
							prev_state = current_state;
							current_state = sys_timeout_action(prev_state);

							if (current_state == LOCKED) {
							//ACA ENVIO PARA PRENDER LEDs
							}
						}
						default:
							break;
					}
			    }
			vTaskDelay((TickType_t)(TASK_sys_PERIOD_MS_ / portTICK_PERIOD_MS));
		}
}


sys_estados sys_button_pressed_action(sys_estados current_state){

	sys_estados newState = FIN_TABLA;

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


sys_estados sys_button_released_action(sys_estados current_state){

	return IDDLE;	//Siempre se pasa al mismo estado
}

sys_estados sys_timeout_action(sys_estados current_state){

	sys_estados newState = FIN_TABLA;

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
