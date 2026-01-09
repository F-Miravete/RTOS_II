/*
 * mem_management.c
 *
 *  Created on: Nov 20, 2023
 *      Author: santiagobualo
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#include "driver.h"
#include "ao_led.h"
#include "task_fsm.h"

#include "mem_management.h"


queue_mem_struct MemAllocationArray[MEM_MAX_SEGMENTS];		//Estructura en donde voy a guardar una copia de cada memptr

Memory_t MemBlockForFSM;
Memory_t MemBlockForGreenLed;
Memory_t MemBlockForRedLed;

void mem_management_init(MEMORY_SOURCES whoami,uint32_t elementSize,uint32_t memSize){

	switch (whoami) {
		case GREEN_LED:
			MemBlockForGreenLed.CantidadDeBloques = memSize;
			MemBlockForGreenLed.TamañoDeBloque = elementSize;
			MemBlockForGreenLed.memPointer = pvPortMalloc(memSize*elementSize);
			MemBlockForGreenLed.BloquesUsados = 0;
			break;
		case RED_LED:
			MemBlockForRedLed.CantidadDeBloques = memSize;
			MemBlockForRedLed.TamañoDeBloque = elementSize;
			MemBlockForRedLed.memPointer = pvPortMalloc(memSize*elementSize);
			MemBlockForRedLed.BloquesUsados = 0;
			break;
		case FSM_MEMORY:
			MemBlockForFSM.CantidadDeBloques = memSize;
			MemBlockForFSM.TamañoDeBloque = elementSize;
			MemBlockForFSM.memPointer = pvPortMalloc(memSize*elementSize);
			MemBlockForFSM.BloquesUsados = 0;
			break;

	}


}

queue_mem_struct * mem_assing_new_memory_block(uint32_t elementSize,uint32_t memSize){

	queue_mem_struct * myQueueptr = 0;
	for (int i=0;i<MEM_MAX_SEGMENTS;i++){

		if (MemAllocationArray[i].sizeOfMem==0){	//El segmento está vacío
			MemAllocationArray[i].sizeOfMem=memSize;
			MemAllocationArray[i].sizeOfObject=elementSize;

			taskENTER_CRITICAL();
			void * memptr = pvPortMalloc(memSize*elementSize);
			taskEXIT_CRITICAL();
			MemAllocationArray[i].currentpositionptr=memptr;
			MemAllocationArray[i].originptr=memptr;
			myQueueptr = &MemAllocationArray[i];
			break;
		}
	}

return myQueueptr;
}

void mem_free_memory_block(queue_mem_struct * mempointer){

	mempointer->sizeOfMem = 0;
	mempointer->sizeOfObject = 0;
	taskENTER_CRITICAL();
	vPortFree(mempointer->originptr);
	taskEXIT_CRITICAL();
	mempointer->currentpositionptr = 0;
	mempointer->originptr = 0;


}


BaseType_t add_to_my_memory_block(MEMORY_SOURCES who,void * evento){

	BaseType_t error= -1;
	switch (who) {
			case GREEN_LED:
				if (MemBlockForGreenLed.BloquesUsados < MemBlockForGreenLed.CantidadDeBloques){
					event_t_ * ledevento = (event_t_ * ) evento;

					event_t_ * memPointer = (event_t_ *) MemBlockForGreenLed.memPointer;
					*memPointer = *ledevento;
					MemBlockForGreenLed.memPointer += MemBlockForGreenLed.TamañoDeBloque;
					MemBlockForGreenLed.BloquesUsados ++ ;
					error = 1;
				}
				break;
			case RED_LED:
				if (MemBlockForRedLed.BloquesUsados < MemBlockForRedLed.CantidadDeBloques){
					event_t_ * ledevento = (event_t_ * ) evento;
					event_t_ * memPointer = (event_t_ *) MemBlockForRedLed.memPointer;
					*memPointer= *(ledevento);
					MemBlockForRedLed.memPointer += MemBlockForRedLed.TamañoDeBloque;
					MemBlockForRedLed.BloquesUsados ++ ;
					error = 1;
				}
				break;
			case FSM_MEMORY:
				if (MemBlockForFSM.BloquesUsados < MemBlockForFSM.CantidadDeBloques){
					fsm_eventos * fsmevento = (fsm_eventos *) evento;
					fsm_eventos * memPointer = (fsm_eventos *) MemBlockForRedLed.memPointer;
					*(memPointer)= *(fsmevento);
					MemBlockForFSM.memPointer += MemBlockForFSM.TamañoDeBloque;
					MemBlockForFSM.BloquesUsados ++ ;
					error = 1;
				}
				break;

		}

	return error;

}


BaseType_t get_from_muy_memory_block(MEMORY_SOURCES who,void * evento){

	BaseType_t error= -1;
	switch (who) {
			case GREEN_LED:
				if (MemBlockForGreenLed.BloquesUsados >0){
					event_t_ * ledevento;
					event_t_ * memPointer = (event_t_ *) MemBlockForGreenLed.memPointer;
					*ledevento = *memPointer;
					MemBlockForGreenLed.memPointer -= MemBlockForGreenLed.TamañoDeBloque;
					MemBlockForGreenLed.BloquesUsados -- ;
					evento = (void * )ledevento;	//Aca devuelvo el parametro

					error = 1;
				}
				break;
			case RED_LED:
				if (MemBlockForRedLed.BloquesUsados >0){
					event_t_ * ledevento;
					event_t_ * memPointer = (event_t_ *) MemBlockForRedLed.memPointer;
					*(ledevento)=*memPointer;
					MemBlockForRedLed.memPointer -= MemBlockForRedLed.TamañoDeBloque;
					MemBlockForRedLed.BloquesUsados -- ;
					evento = (void * )ledevento;	//Aca devuelvo el parametro
					error = 1;
				}
				break;
			case FSM_MEMORY:
				if (MemBlockForFSM.BloquesUsados >0){
					fsm_eventos * fsmevento;
					fsm_eventos * memPointer = (fsm_eventos *) MemBlockForRedLed.memPointer;
					*(fsmevento)=*(memPointer);
					MemBlockForFSM.memPointer -= MemBlockForFSM.TamañoDeBloque;
					MemBlockForFSM.BloquesUsados -- ;
					evento = (void * )fsmevento;	//Aca devuelvo el parametro
					error = 1;
				}
				break;

		}

	return error;

}


