/*
 * tca9548a.c
 *
 *  Created on: Dec 21, 2026
 *      Author: sir_l
 */

#include "tca9548a.h"
#include "i2c_bus.h"
#include "driver/i2c_master.h"
#include "esp_log.h"

static const char *TAG = "tca9548a";

/* Handle for the registered multiplexer device */
static i2c_master_dev_handle_t mux_handle = NULL;

/* I2C communication speed */
#define TCA9548A_I2C_SPEED_HZ    100000

/* I2C communication timeout */
#define TCA9548A_TIMEOUT_MS     100


esp_err_t tca9548a_init(void)
{
    /* Avoid registering the device more than once */
    if (mux_handle != NULL) {
        ESP_LOGW(TAG, "Multiplexer is already initialized.");
        return ESP_OK;
    }

    /* Retrieve the existing shared I2C bus */
    i2c_master_bus_handle_t bus_handle = i2c_bus_get_handle();

    if (bus_handle == NULL) {
        ESP_LOGE(TAG, "Failed to retrieve I2C bus handle.");
        return ESP_ERR_INVALID_STATE;
    }

    /* Configure the multiplexer as an I2C device */
    i2c_device_config_t mux_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = TCA9548A_I2C_ADDRESS,
        .scl_speed_hz = TCA9548A_I2C_SPEED_HZ
    };

    /* Register multiplexer on the existing I2C bus */
    esp_err_t err = i2c_master_bus_add_device(
        bus_handle,
        &mux_config,
        &mux_handle
    );

    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to register multiplexer: %s",
                 esp_err_to_name(err));
        mux_handle = NULL;
        return err;
    }

    /* Start with all channels disconnected */
    err = tca9548a_disable_all_channels();

    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to disable multiplexer channels.");

        i2c_master_bus_rm_device(mux_handle);
        mux_handle = NULL;

        return err;
    }

    ESP_LOGI(TAG, "TCA9548A initialized successfully.");

    return ESP_OK;
}


esp_err_t tca9548a_select_channel(uint8_t channel)
{
    /* Validate requested channel */
    if (channel >= TCA9548A_NUM_CHANNELS) {
        ESP_LOGE(TAG, "Invalid multiplexer channel: %u", channel);
        return ESP_ERR_INVALID_ARG;
    }

    if (mux_handle == NULL) {
        ESP_LOGE(TAG, "Multiplexer has not been initialized.");
        return ESP_ERR_INVALID_STATE;
    }

    /* Generate channel selection bitmask */
    uint8_t command = (1U << channel);

    /* Send channel selection command */
    esp_err_t err = i2c_master_transmit(
        mux_handle,
        &command,
        sizeof(command),
        TCA9548A_TIMEOUT_MS
    );

    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to select channel %u: %s",
                 channel, esp_err_to_name(err));
        return err;
    }

    return ESP_OK;
}


esp_err_t tca9548a_disable_all_channels(void)
{
    if (mux_handle == NULL) {
        ESP_LOGE(TAG, "Multiplexer has not been initialized.");
        return ESP_ERR_INVALID_STATE;
    }

    /* 0x00 disconnects all downstream channels */
    uint8_t command = 0x00;

    return i2c_master_transmit(
        mux_handle,
        &command,
        sizeof(command),
        TCA9548A_TIMEOUT_MS
    );
}
