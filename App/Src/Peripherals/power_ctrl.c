/*
 * power_ctrl.c
 *
 *  Created on: Sep 3, 2026
 *      Author: Isabella Vecchi Ferreira
 */

#include "hal_rtc.h"

uint8_t pwrCtrl_setup(
	hal_rtc_info_t			* rtc_info_p,
	resetClockSystem_cb_t	resetClk_fn
){
	uint8_t result = HAL_RTC_ERROR;

	if (resetClk_fn)
	{
		rtc_info_p->resetClk_fn = resetClk_fn;

		if (rtc_info_p->wakeUp_cb
		&&	rtc_info_p->sleep_sec > 0)
			result = hal_rtc_setup(rtc_info_p);
	}

	return result;
}


void pwrCtrl_enterStopMode(void)
{
	hal_rtc_enterStopMode();
}
