#ifndef HUMIDITY_H
#define HUMIDITY_H

#include "esp_err.h"
#include "driver/gpio.h"
#include "system/data_types.h"

#define DHT_TIMEOUT_US 1000
static gpio_num_t dht_pin;

esp_err_t dht_init(gpio_num_t pin);
esp_err_t dht_read(humidity_data_t *data);

#endif