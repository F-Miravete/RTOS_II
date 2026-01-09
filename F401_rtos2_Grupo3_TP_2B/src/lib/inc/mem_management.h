/*
 * mem_management.h
 *
 *  Created on: Nov 20, 2023
 *      Author: santiagobualo
 */

#ifndef LIB_INC_MEM_MANAGEMENT_H_
#define LIB_INC_MEM_MANAGEMENT_H_

#define MEM_MAX_SEGMENTS 10

#define MEM_SIZE 64	//Cantidad de bytes por bloque de memoria


typedef struct {
void * originptr;
void * currentpositionptr;
uint32_t sizeOfObject;
uint32_t sizeOfMem;
}queue_mem_struct;


typedef enum {
	GREEN_LED,
	RED_LED,
	FSM_MEMORY,
}MEMORY_SOURCES;

typedef struct {
	void * memPointer;
	uint8_t CantidadDeBloques;
	uint8_t TamañoDeBloque;
	uint8_t BloquesUsados;
}Memory_t;

void mem_management_init(MEMORY_SOURCES who,uint32_t elementSize,uint32_t memSize);

queue_mem_struct * mem_assing_new_memory_block(uint32_t elementSize,uint32_t memSize);


BaseType_t add_to_my_memory_block(MEMORY_SOURCES who,void * evento);
BaseType_t get_from_muy_memory_block(MEMORY_SOURCES who,void * evento);


void mem_free_memory_block(queue_mem_struct * mempointer);





#endif /* LIB_INC_MEM_MANAGEMENT_H_ */
