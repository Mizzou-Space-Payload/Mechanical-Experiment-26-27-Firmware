/*
 * spi_bus.c
 *
 * Created on: Dec 20, 2026
 * Author: sir_l
 */

#include "spi_bus.h"
#include "driver/gpio.h"

#define MOSI GPIO_NUM_9
#define MISO GPIO_NUM_8
#define SCK GPIO_NUM_7

static const char *TAG = "spi_bus";
static const spi_host_device_t spi_host = SPI2_HOST;

/* Initializes the shared SPI bus. */
esp_err_t spi_bus_init(void) {

    spi_bus_config_t bus_config = {
        .mosi_io_num = MOSI,
        .miso_io_num = MISO,
        .sclk_io_num = SCK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
    };

    esp_err_t err = spi_bus_initialize(SPI2_HOST, &bus_config, SPI_DMA_CH_AUTO);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize SPI bus...");
        return err;
    }

    return ESP_OK;
}

/*
 * Returns the SPI host used by the shared bus.
 * Device drivers use this host when registering their devices.
 */
esp_err_t spi_bus_get_host(spi_host_device_t *spi_handle) {

    if (spi_handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    *spi_handle = spi_host;
    return ESP_OK;
}