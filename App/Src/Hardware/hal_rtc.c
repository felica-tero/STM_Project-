/*
 * hal_rtc.c
 *
 *  Created on: Sep 22, 2026
 *      Author: Isabella Vecchi Ferreira
 */

#include "hal_rtc.h"

#include "rtc.h"


extern RTC_HandleTypeDef hrtc;
static hal_rtc_info_t * rtc_info = NULL;

void HAL_RTCEx_WakeUpTimerEventCallback(RTC_HandleTypeDef *hrtc);
static uint8_t hal_rtc_initTimer(uint32_t sleep_sec);


uint8_t hal_rtc_setup(hal_rtc_info_t * rtc_info_p)
{
	uint8_t result = HAL_RTC_ERROR;

	if (rtc_info_p)
	{
		rtc_info = rtc_info_p;
		result = hal_rtc_initTimer(rtc_info->sleep_sec);
	}

	return result;
}

void hal_rtc_enterStopMode(void)
{

	// Susprende o Tick do HAL para economizar energia no modo Low-Power
	HAL_SuspendTick();

	// Entra em STOP Mode (Wakeup via RTC EXTI Line)
	HAL_PWR_EnterSTOPMode(PWR_LOWPOWERREGULATOR_ON, PWR_STOPENTRY_WFI);

	// --- MCU ACORDA AQUI (Após os sleep_sec s) ---

	// Restaura o System Clock e o SysTick (ao sair do STOP mode, o clock volta em HSI/MSI)
	if (rtc_info->resetClk_fn)
		rtc_info->resetClk_fn();

	HAL_ResumeTick();
}


static uint8_t hal_rtc_initTimer(uint32_t sleep_sec)
{
	uint8_t result = HAL_RTC_ERROR;
	uint32_t sleep_ticks = 0;

	if (sleep_sec <= HAL_RTC_MAX_SLEEP_TIME_S)
	{
		// Configura o Wakeup Timer do RTC para 30 segundos
		// Usando RTCCLK / 16 (assumindo LSE de 32.768kHz: 32768 / 16 = 2048 Hz)
		// Valor = (30s * 2048Hz) - 1 = 61439
		sleep_ticks = (sleep_sec * 2048) - 1;

		if (HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, sleep_ticks, RTC_WAKEUPCLOCK_RTCCLK_DIV16) == HAL_OK)
		{
			result = HAL_RTC_OK;
		}
	}

	return result;
}


/**
  * @brief Callback acionado pela interrupção do RTC Wakeup Timer
  */
void HAL_RTCEx_WakeUpTimerEventCallback(RTC_HandleTypeDef *hrtc)
{
	if (rtc_info->wakeUp_cb)
		rtc_info->wakeUp_cb();
}
