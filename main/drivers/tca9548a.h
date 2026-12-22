/*
 * tca9548a.h
 *
 *  Created on: Dec 21, 2026
 *      Author: sir_l
 */

#ifndef MECHANICAL_EXPERIMENT_26_27_FIRMWARE_MAIN_DRIVERS_TCA9548A_H_
#define MECHANICAL_EXPERIMENT_26_27_FIRMWARE_MAIN_DRIVERS_TCA9548A_H_

#include <stdint.h>
#include "esp_err.h"

#define TCA9548A_I2C_ADDRESS 0x70
#define TCA9548A_NUM_CHANNELS 8

/*
Retrieves the existing I2C bus handle and registers
the multiplexer as an I2C device.

Returns ESP_OK on success, otherwise an error code.
*/
esp_err_t tca9548a_init(void);

/*
Select an I2C channel on the multiplexer.

parameter: channel number (0-7)

returns ESP_OK on success, otherwise an error code.
*/
esp_err_t tca9548_select_channel(uint8_t channel);

/*
Disconnect all downstream I2C channels.

returns ESP_OK on success, otherwise an error code.
*/
esp_err_t tca9548a_disable_all_channels(void);

#endif /* MECHANICAL_EXPERIMENT_26_27_FIRMWARE_MAIN_DRIVERS_TCA9548A_H_ */
