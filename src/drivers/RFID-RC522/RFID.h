#ifndef RFID_H
#define RFID_H

#include "esp_err.h"
#include "driver/spi_master.h"

esp_err_t RFID_init(void);
esp_err_t RFID_request(uint8_t *tag_type);
esp_err_t RFID_get_uid(uint8_t *uid);

#endif