/*
 * led_driver.h
 *
 *  Created on: Dec 4, 2023
 *      Author: fert2
 */

#ifndef DRIVER_INC_LED_DRIVER_H_
#define DRIVER_INC_LED_DRIVER_H_

#include "stm32f4xx_hal.h"


/**
 * @brief Enumeration representing the possible states of the RGB LED.
 */
typedef enum
{
    LED_RGB_STATE_OFF,   /**< LED is off. */
    LED_RGB_STATE_ON,    /**< LED is on. */
    LED_RGB_STATE_BLINK  /**< LED is blinking. */
} led_state_t;

/**
 * @brief Enumeration representing the possible colors of the RGB LED.
 */
typedef enum
{
    LED_RGB_COLOR_RED,    /**< Red color. */
    LED_RGB_COLOR_GREEN,  /**< Green color. */
    LED_RGB_COLOR_BLUE,   /**< Blue color. */
    LED_RGB_COLOR_YELLOW, /**< Yellow color. */
    LED_RGB_COLOR_VIOLET, /**< Violet color. */
    LED_RGB_COLOR_CYAN,   /**< Cyan color. */
    LED_RGB_COLOR_WHITE   /**< White color. */
} led_color_t;

/**
 * @brief Structure representing an RGB LED object.
 */
typedef struct
{
    GPIO_TypeDef *red_led_port;    /**< GPIO port for the red LED. */
    uint16_t red_led_pin;          /**< GPIO pin for the red LED. */
    GPIO_TypeDef *green_led_port;  /**< GPIO port for the green LED. */
    uint16_t green_led_pin;        /**< GPIO pin for the green LED. */
    GPIO_TypeDef *blue_led_port;   /**< GPIO port for the blue LED. */
    uint16_t blue_led_pin;         /**< GPIO pin for the blue LED. */
    uint8_t blink_task_priority;   /**< Priority of the blinking task. */
    led_color_t color;             /**< Current color of the LED. */
    led_state_t state;             /**< Current state of the LED. */
    uint8_t id;                    /**< Identifier for the LED. */
} led_rgb_obj_t;

/**
 * @brief Initializes the RGB LED object.
 *
 * This function initializes the GPIO pins and other parameters for the RGB LED.
 *
 * @param led_obj Pointer to the RGB LED object to be initialized.
 * @return 0 if successful, -1 otherwise.
 */
int led_rgb_init(led_rgb_obj_t *led_obj);

/**
 * @brief Sets the state of the RGB LED.
 *
 * This function sets the state of the RGB LED to either ON, OFF, or BLINK.
 *
 * @param led_obj Pointer to the RGB LED object.
 * @param state Desired state of the LED.
 */
void led_rgb_set_state(led_rgb_obj_t *led_obj, led_state_t state);

/**
 * @brief Sets the color of the RGB LED.
 *
 * This function sets the color of the RGB LED to one of the predefined colors.
 *
 * @param led_obj Pointer to the RGB LED object.
 * @param color Desired color of the LED.
 */
void led_rgb_set_color(led_rgb_obj_t *led_obj, led_color_t color);


#endif /* DRIVER_INC_LED_DRIVER_H_ */
