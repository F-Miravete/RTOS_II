/*
 * led_driver.c
 *
 *  Created on: Dec 4, 2023
 *      Author: fert2
 */

#include <stdint.h>
#include <stdbool.h>
#include "FreeRTOS.h"
#include "task.h"
#include "led_driver.h"


#define LED_ON 1
#define LED_OFF 0
#define MAX_LED_RGB_QTY 3

static uint8_t led_rgb_cont = 0;



void write_led_color(led_rgb_obj_t *ld, led_color_t color)
{
    switch (color)
    {
    case LED_RGB_COLOR_RED:
        HAL_GPIO_WritePin(ld->red_led_port, ld->red_led_pin, LED_ON);
        HAL_GPIO_WritePin(ld->blue_led_port, ld->blue_led_pin, LED_OFF);
        HAL_GPIO_WritePin(ld->green_led_port, ld->green_led_pin, LED_OFF);
        break;
    case LED_RGB_COLOR_GREEN:
        HAL_GPIO_WritePin(ld->red_led_port, ld->red_led_pin, LED_OFF);
        HAL_GPIO_WritePin(ld->blue_led_port, ld->blue_led_pin, LED_ON);
        HAL_GPIO_WritePin(ld->green_led_port, ld->green_led_pin, LED_OFF);
        break;
    case LED_RGB_COLOR_BLUE:
        HAL_GPIO_WritePin(ld->red_led_port, ld->red_led_pin, LED_OFF);
        HAL_GPIO_WritePin(ld->blue_led_port, ld->blue_led_pin, LED_ON);
        HAL_GPIO_WritePin(ld->green_led_port, ld->green_led_pin, LED_OFF);
        break;
    case LED_RGB_COLOR_YELLOW:
        HAL_GPIO_WritePin(ld->red_led_port, ld->red_led_pin, LED_ON);
        HAL_GPIO_WritePin(ld->blue_led_port, ld->blue_led_pin, LED_OFF);
        HAL_GPIO_WritePin(ld->green_led_port, ld->green_led_pin, LED_ON);
        break;
    case LED_RGB_COLOR_VIOLET:
        HAL_GPIO_WritePin(ld->red_led_port, ld->red_led_pin, LED_ON);
        HAL_GPIO_WritePin(ld->blue_led_port, ld->blue_led_pin, LED_ON);
        HAL_GPIO_WritePin(ld->green_led_port, ld->green_led_pin, LED_OFF);
        break;
    case LED_RGB_COLOR_CYAN:
        HAL_GPIO_WritePin(ld->red_led_port, ld->red_led_pin, LED_OFF);
        HAL_GPIO_WritePin(ld->blue_led_port, ld->blue_led_pin, LED_ON);
        HAL_GPIO_WritePin(ld->green_led_port, ld->green_led_pin, LED_ON);
        break;
    case LED_RGB_COLOR_WHITE:
        HAL_GPIO_WritePin(ld->red_led_port, ld->red_led_pin, LED_ON);
        HAL_GPIO_WritePin(ld->blue_led_port, ld->blue_led_pin, LED_ON);
        HAL_GPIO_WritePin(ld->green_led_port, ld->green_led_pin, LED_ON);
        break;
    default:
        HAL_GPIO_WritePin(ld->red_led_port, ld->red_led_pin, LED_OFF);
        HAL_GPIO_WritePin(ld->blue_led_port, ld->blue_led_pin, LED_OFF);
        HAL_GPIO_WritePin(ld->green_led_port, ld->green_led_pin, LED_OFF);
        break;
    }
}



void write_led_off(led_rgb_obj_t *ld)
{
    HAL_GPIO_WritePin(ld->red_led_port, ld->red_led_pin, LED_OFF);
    HAL_GPIO_WritePin(ld->blue_led_port, ld->blue_led_pin, LED_OFF);
    HAL_GPIO_WritePin(ld->green_led_port, ld->green_led_pin, LED_OFF);
}



void ledTask(void *pvParameters)
{
    led_rgb_obj_t *led_ = (led_rgb_obj_t *)pvParameters;
    bool blink_st = false;

    while (1)
    {

        switch (led_->state)
        {
        case LED_RGB_STATE_OFF:

            write_led_off(led_);
            break;

        case LED_RGB_STATE_ON:
            write_led_color(led_, led_->color);
            break;

        case LED_RGB_STATE_BLINK:
            blink_st = !blink_st;
            if (blink_st)
            {
                write_led_color(led_, led_->color);
            }
            else
            {
                write_led_off(led_);
            }
            break;

        default:
            break;
        }
        vTaskDelay(pdMS_TO_TICKS(500)); // Retraso de 500 ms
    }
}



int led_rgb_init(led_rgb_obj_t *led_obj)
{

    if (led_rgb_cont >= MAX_LED_RGB_QTY)
    {
        return -1;
    }

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Red led */
    HAL_GPIO_WritePin(led_obj->red_led_port, led_obj->red_led_pin, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin = led_obj->red_led_pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(led_obj->red_led_port, &GPIO_InitStruct);

    /* Green led */
    HAL_GPIO_WritePin(led_obj->green_led_port, led_obj->green_led_pin, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin = led_obj->green_led_pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(led_obj->green_led_port, &GPIO_InitStruct);

    /* Blue led */
    HAL_GPIO_WritePin(led_obj->blue_led_port, led_obj->blue_led_pin, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin = led_obj->blue_led_pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;

    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(led_obj->blue_led_port, &GPIO_InitStruct);

    led_obj->color = LED_RGB_COLOR_RED;
    led_obj->state = LED_RGB_STATE_OFF;

    led_obj->id = led_rgb_cont;

    led_rgb_cont++;

	BaseType_t status;
	status = xTaskCreate(ledTask, "ledTask", 128, (void *)led_obj, tskIDLE_PRIORITY, NULL);
	while (pdPASS != status)
	{
		// error
	}

    return 0;
}


void led_rgb_set_state(led_rgb_obj_t *led_obj, led_state_t state)
{
    led_obj->state = state;
}


void led_rgb_set_color(led_rgb_obj_t *led_obj, led_color_t color)
{
	led_obj->state = color;
}

