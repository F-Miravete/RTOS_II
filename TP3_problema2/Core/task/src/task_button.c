/*
 * task_button.c
 *
 *  Created on: Dec 2, 2023
 *      Author: fert2
 */

/********************** inclusions *******************************************/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "main.h"

/* Scheduler includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

// #include "driver.h"
// #include "ao_led.h"

/********************** macros and definitions *******************************/

#define TASK_PERIOD_MS_ (10)

/********************** internal data declaration ****************************/

/********************** internal functions declaration ***********************/

/********************** internal data definition *****************************/

// static ao_led_t ao_led_;
// static bool led_state_;

/********************** external data definition *****************************/

/********************** internal functions definition ************************/

// void led_state_callback_(ao_led_t* hao, bool state)
//{
//   led_state_ = state;
//   //ELOG("callback, led:%d", led_state_);
// }

/********************** external functions definition ************************/

typedef enum
{
  BTT_NOT_VALID,
  BTT_SHORT,
  BTT_LONG,
  BTT_LOCKED
} btt_action_t;

typedef enum
{
  INVALID,
  WAITING_PRESS,
  DEBOUNCE_PERIOD,
  SHORT_PERIOD,
  LONG_PERIOD,
  LOCKED_PERIOD
} btt_state_t;

#define TIME_WAITING_PRESS 10
#define TIME_DEBOUNCE_PERIOD 100
#define TIME_SHORT_PERIOD 1900
#define TIME_LONG_PERIOD 6000
#define TIME_LOCKED_PERIOD 10

void task_button(void *argument)
{
  uint8_t fsm_btt_state;
  fsm_btt_state = WAITING_PRESS;
  // led_state_ = false;

  // ao_led_init(&ao_led_, led_state_callback_);

  while (true)
  {

    switch (fsm_btt_state)
    {
    case WAITING_PRESS:
      if (!HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin))
      {
        fsm_btt_state = DEBOUNCE_PERIOD;
        printf("DEBOUNCE PERIOD\n\r");
        vTaskDelay((TickType_t)(TIME_DEBOUNCE_PERIOD / portTICK_PERIOD_MS));
      }
      vTaskDelay((TickType_t)(TIME_WAITING_PRESS / portTICK_PERIOD_MS));
      break;
    case DEBOUNCE_PERIOD:
      if (!HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin))
      {
        fsm_btt_state = SHORT_PERIOD;
        printf("SHORT PERIOD\n\r");
        vTaskDelay((TickType_t)(TIME_SHORT_PERIOD / portTICK_PERIOD_MS));
      }
      else
      {
        fsm_btt_state = WAITING_PRESS;
        printf("WAITING PERIOD\n\r");
      }
      break;
    case SHORT_PERIOD:
      if (!HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin))
      {
        fsm_btt_state = LONG_PERIOD;
        printf("LONG PERIOD\n\r");
        vTaskDelay((TickType_t)(TIME_LONG_PERIOD / portTICK_PERIOD_MS));
      }
      else
      {
        fsm_btt_state = WAITING_PRESS;
        printf("WAITING PERIOD\n\r");
      }
      break;
    case LONG_PERIOD:
      if (!HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin))
      {
        fsm_btt_state = LOCKED_PERIOD;
        printf("LOCKED PERIOD\n\r");
        vTaskDelay((TickType_t)(TIME_LOCKED_PERIOD / portTICK_PERIOD_MS));
      }
      else
      {
        fsm_btt_state = WAITING_PRESS;
        printf("WAITING PERIOD\n\r");
      }
      break;
    case LOCKED_PERIOD:
      if (HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin))
      {
        fsm_btt_state = WAITING_PRESS;
        printf("WAITING PERIOD\n\r");
      }
      break;
    default:
      break;
    }

    // HAL_GPIO_TogglePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin);
    // HAL_GPIO_TogglePin(LED_RED_GPIO_Port, LED_RED_Pin);
  }
}

/********************** end of file ******************************************/
