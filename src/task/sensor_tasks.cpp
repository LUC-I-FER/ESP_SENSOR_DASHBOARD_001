#include "../drivers/mpu6050/mpu6050.h"
#include "../system/rtos_handles.h"
#include "../drivers/dth/humidity.h"
#include "../drivers/RFID-RC522/RFID.h"
#include "logger.h"
#include "driver/gpio.h"

void mpu6050_task(void *pvParameters)
{
    printf("[MPU TASK] Started\n");

    mpu6050_data_t data;

    printf("[MPU TASK] Calling init...\n");

    bool init_ok = mpu6050_init();

    if (!init_ok)
    {
        printf("[MPU TASK] INIT FAILED!\n");
    }
    else
    {
        printf("[MPU TASK] INIT SUCCESS\n");
    }

    printf("[MPU TASK] Entering loop...\n");

    while (1)
    {
        if (mpu6050_read(&data))
        {
            // printf("[MPU TASK] Read OK\n");

            if (mpu6050Queue != NULL)
            {
                xQueueOverwrite(mpu6050Queue, &data);
            }
            else
            {
                printf("[MPU TASK] Queue NULL!\n");
            }
        }
        else
        {
            printf("[MPU TASK] Read FAILED\n");
        }

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

void dht_task(void *pvParameters)
{
    printf("[DHT TASK] Started\n");

    humidity_data_t data;

    esp_err_t ret = dht_init(GPIO_NUM_4);

    if (ret != ESP_OK)
    {
        printf("[DHT TASK] Init FAILED: %d\n", ret);
        vTaskDelete(NULL);
        return;
    }

    printf("[DHT TASK] Init SUCCESS\n");

    while (1)
    {
        ret = dht_read(&data);

        if (ret == ESP_OK)
        {
            // printf("[DHT] Temp: %.2f  Humidity: %.2f\n", data.temp, data.humidity);

            if (DHT12Queue != NULL)
            {
                xQueueOverwrite(DHT12Queue, &data);
            }
            else
            {
                printf("[DHT] Queue NULL!\n");
            }
        }
        else
        {
            printf("[DHT] Read FAILED: %d\n", ret);
        }

        // VERY IMPORTANT: give WiFi + TCP/IP stack time
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void rfid_task(void *pvParameters)
{
    printf("[RFID TASK] Started\n");

    rfid_data_t data;
    uint8_t tag_type;

    esp_err_t ret = RFID_init();

    if (ret != ESP_OK)
    {
        printf("[RFID TASK] Init FAILED: %d\n", ret);
        vTaskDelete(NULL);   // Stop this task safely
        return;
    }

    printf("[RFID TASK] Init SUCCESS\n");

    while (1)
    {
        ret = RFID_request(&tag_type);

        if (ret == ESP_OK)
        {
            // printf("[RFID] Tag detected\n");

            ret = RFID_get_uid(data.uid);

            if (ret == ESP_OK)
            {
                // printf("[RFID] UID: %02X %02X %02X %02X %02X\n",
                //        data.uid[0],
                //        data.uid[1],
                //        data.uid[2],
                //        data.uid[3],
                //        data.uid[4]);

                if (RFIDQueue != NULL)
                {
                    xQueueOverwrite(RFIDQueue, &data);
                }
                else
                {
                    printf("[RFID] Queue NULL!\n");
                }
            }
            else
            {
                printf("[RFID] UID read FAILED: %d\n", ret);
            }
        }

        vTaskDelay(pdMS_TO_TICKS(300));   // IMPORTANT: yield CPU
    }
}