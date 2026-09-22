/*
 * app.h
 *
 *  Created on: Sep 3, 2026
 *      Author: Isabella Vecchi Ferreira
 */

#ifndef INC_APP_H_
#define INC_APP_H_

#define AIN_pin_1_Pin GPIO_PIN_0
#define AIN_pin_1_GPIO_Port GPIOA
#define AIN_pin_2_Pin GPIO_PIN_1
#define AIN_pin_2_GPIO_Port GPIOA
#define AIN_pin_3_Pin GPIO_PIN_2
#define AIN_pin_3_GPIO_Port GPIOA
#define AIN_pin_4_Pin GPIO_PIN_3
#define AIN_pin_4_GPIO_Port GPIOA
#define USER_LED_Pin GPIO_PIN_4
#define USER_LED_GPIO_Port GPIOB

#include "hal_rtc.h"

void app_setup(resetClockSystem_cb_t cb_fn);
void app_loop(void);

void app_errorHandler(void);

#endif /* INC_APP_H_ */
