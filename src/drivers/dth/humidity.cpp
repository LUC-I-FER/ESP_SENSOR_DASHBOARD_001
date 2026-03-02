#include "humidity.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_rom_sys.h"

static int wait_for_level(int level){
    int count = 0;

    while (gpio_get_level(dht_pin) == level){
        if (++count > DHT_TIMEOUT_US){
            return -1;
        }

        esp_rom_delay_us(1);

        // Allow scheduler occasionally
        if (count % 100 == 0){
            taskYIELD();
        }
    }

    return count;
}

esp_err_t dht_init(gpio_num_t pin){
    dht_pin = pin;

    gpio_config_t io_config = {};
    io_config.pin_bit_mask = (1ULL << pin);
    io_config.mode = GPIO_MODE_OUTPUT_OD;
    io_config.pull_up_en = GPIO_PULLUP_ENABLE;

    esp_err_t ret = gpio_config(&io_config);

    if(ret == ESP_OK){
        printf("[DHT] Init OK\n");
    } else {
        printf("[DHT] Init FAILED: %d\n", ret);
    }

    return ret;
}

esp_err_t dht_read(humidity_data_t *data){
    uint8_t Data[5] = {0};

    gpio_set_direction(dht_pin, GPIO_MODE_OUTPUT);
    gpio_set_level(dht_pin, 0);
    vTaskDelay(pdMS_TO_TICKS(18));

    gpio_set_level(dht_pin, 1);
    esp_rom_delay_us(30);

    gpio_set_direction(dht_pin, GPIO_MODE_INPUT);

    if(wait_for_level(0) < 0) return ESP_ERR_TIMEOUT;
    if(wait_for_level(1) < 0) return ESP_ERR_TIMEOUT;

    for (int i = 0; i < 40; i++){
        if (wait_for_level(0) < 0) return ESP_ERR_TIMEOUT;

        int high_time = wait_for_level(1);
        if (high_time < 0) return ESP_ERR_TIMEOUT;

        Data[i / 8] <<= 1;
        if (high_time > 40){
            Data[i / 8] |= 1;
        }
    }

    if ((uint8_t)(Data[0] + Data[1] + Data[2] + Data[3]) != Data[4]){
        return ESP_ERR_INVALID_CRC;
    }

    data->humidity = Data[0];
    data->temp = Data[2];

    return ESP_OK;
}