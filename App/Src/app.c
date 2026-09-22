/*
 * app.c
 *
 *  Created on: Sep 3, 2026
 *      Author: Isabella Vecchi Ferreira
 */
#include "app.h"

#include <stdio.h>
#include <stdint.h>

#include "stm32l0xx_hal.h"

#include "power_ctrl.h"
#include "soil_sensor.h"


static volatile uint8_t wakeup_flag = 0;
static uint32_t adc_val = 0;

static void app_wakeUp_callback(void);

hal_rtc_info_t rtc_info = {
		.sleep_sec = 10,
		.wakeUp_cb = app_wakeUp_callback
};

void app_setup(resetClockSystem_cb_t resetClk_fn)
{
	if (HAL_RTC_OK != pwrCtrl_setup(
			&rtc_info,
			resetClk_fn				))
	{
		app_errorHandler();
	}

	soilSensor_init();
}


void app_loop()
{
	HAL_GPIO_TogglePin(USER_LED_GPIO_Port, USER_LED_Pin);
	HAL_Delay(1000);

	pwrCtrl_enterStopMode();

	if (wakeup_flag == 1)
	{
		wakeup_flag = 0;

		// 1. Inicia conversão ADC por polling
		adc_val = soilSensor_getUmidity_raw();

		// 2. Processa o dado (ex: salva em RAM, envia via UART, etc.)
	}
}


void app_errorHandler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}


static void app_wakeUp_callback(void)
{
	wakeup_flag = 1;
}
