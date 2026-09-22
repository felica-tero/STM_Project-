/*
 * power_ctrl.h
 *
 *  Created on: Sep 3, 2026
 *      Author: Isabella Vecchi Ferreira
 */

#ifndef INC_PERIPHERALS_POWER_CTRL_H_
#define INC_PERIPHERALS_POWER_CTRL_H_

#include <stdint.h>

#include "hal_rtc.h"

uint8_t pwrCtrl_setup(
	hal_rtc_info_t			* rtc_info_p,
	resetClockSystem_cb_t	resetClk_fn
);

void pwrCtrl_enterStopMode(void);

#endif /* INC_PERIPHERALS_POWER_CTRL_H_ */
