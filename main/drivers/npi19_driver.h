/*
 * npi19_driver.h
 *
 *  Created on: Dec 20, 2026
 *      Author: sir_l
 */


#ifndef NPI19_DRIVER_H
#define NPI19_DRIVER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

/* NPI-19 I2C Configuration */
#define NPI19_I2C_ADDRESS       0x28

/* Sensor pressure range */
#define NPI19_PRESSURE_MIN_PSI  0.0f
#define NPI19_PRESSURE_MAX_PSI  30.0f

/**
 * Initialize an NPI-19 pressure sensor.
 *
 * The I2C bus must already be initialized before calling this function.
 * The appropriate TCA9548A channel must be selected by the caller.
 *
 * return ESP_OK on success, otherwise an error code.
 */
esp_err_t npi19_init(void);

/**
 * Read pressure from an NPI-19 sensor.
 *
 * The appropriate TCA9548A channel must be selected before calling.
 *
 * pressure_psi Pointer to store the pressure reading in PSI.
 * ESP_OK on success, otherwise an error code.
 */
esp_err_t npi19_read_pressure(float *pressure_psi);

/**
 * Check whether an NPI-19 sensor is responding over I2C.
 *
 * The appropriate TCA9548A channel must be selected before calling.
 *
 * true if the sensor responds, false otherwise.
 */
bool npi19_is_connected(void);

#endif // NPI19_DRIVER_H
