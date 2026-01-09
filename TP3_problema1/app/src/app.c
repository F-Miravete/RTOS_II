/*
 * app.c
 *
 *  Created on: Dec 2, 2023
 *      Author: fert2
 */

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <main.h>

/* Scheduler includes. */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

#include "led_driver.h"

led_rgb_obj_t ledRGB1 = {
	.red_led_port = LED_RED_GPIO_Port,
	.red_led_pin =LED_RED_Pin,
	.green_led_port = LED_GREEN_GPIO_Port,
	.green_led_port =LED_GREEN_Pin,
	.blue_led_port = LED_BLUE_GPIO_Port,
	.blue_led_pin =LED_BLUE_Pin,
	.blink_task_priority = tskIDLE_PRIORITY
};

void app_task(void *argument)
{
	led_rgb_init(&ledRGB1);

	while (1)
	{
		led_rgb_set_state(&ledRGB1, LED_RGB_STATE_ON);
		led_rgb_set_color(&ledRGB1, LED_RGB_COLOR_YELLOW);
		vTaskDelay(pdMS_TO_TICKS(2000));

		led_rgb_set_state(&ledRGB1, LED_RGB_STATE_BLINK);
		led_rgb_set_color(&ledRGB1, LED_RGB_COLOR_CYAN);
		vTaskDelay(pdMS_TO_TICKS(2000));

		led_rgb_set_state(&ledRGB1, LED_RGB_STATE_ON);
		led_rgb_set_color(&ledRGB1, LED_RGB_COLOR_BLUE);
		vTaskDelay(pdMS_TO_TICKS(2000));

		led_rgb_set_state(&ledRGB1, LED_RGB_STATE_ON);
		led_rgb_set_color(&ledRGB1, LED_RGB_COLOR_WHITE);
		vTaskDelay(pdMS_TO_TICKS(2000));

		led_rgb_set_state(&ledRGB1, LED_RGB_STATE_BLINK);
		led_rgb_set_color(&ledRGB1, LED_RGB_COLOR_VIOLET);
		vTaskDelay(pdMS_TO_TICKS(2000));

		led_rgb_set_state(&ledRGB1, LED_RGB_STATE_OFF);
		vTaskDelay(pdMS_TO_TICKS(2000));
	}
}

void app_init(void)
{
	{
		BaseType_t status;
		status = xTaskCreate(app_task, "app_task", 128, NULL, tskIDLE_PRIORITY,
							 NULL);
		while (pdPASS != status)
		{
			// error
		}
	}
}

/********************** end of file ******************************************/
