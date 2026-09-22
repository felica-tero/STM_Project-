/*
 * hal_rtc.h
 *
 *  Created on: Sep 22, 2026
 *      Author: Isabella Vecchi Ferreira
 */

#ifndef INC_HARDWARE_HAL_RTC_H_
#define INC_HARDWARE_HAL_RTC_H_

#include <stdint.h>

#define HAL_RTC_MAX_SLEEP_TIME_S	0x00200000

typedef void (*resetClockSystem_cb_t)(void);
typedef void (*hal_rtc__WakeUpTimerEventCallback_t)(void);

typedef enum hal_rtc_status_e
{
	HAL_RTC_OK=0,
	HAL_RTC_ERROR,
} hal_rtc_status_t;

typedef struct hal_rtc_info_s
{
	resetClockSystem_cb_t				resetClk_fn;
	uint32_t							sleep_sec;
	hal_rtc__WakeUpTimerEventCallback_t	wakeUp_cb;
} hal_rtc_info_t;

uint8_t hal_rtc_setup(hal_rtc_info_t * rtc_info_p);


void hal_rtc_enterStopMode(void);


#endif /* INC_HARDWARE_HAL_RTC_H_ */
