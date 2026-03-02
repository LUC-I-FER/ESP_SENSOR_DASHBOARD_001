#include "../system/rtos_handles.h"
#include "../system/data_types.h"
#include "../drivers/dma-UART/sender.h"
#include <stdio.h>
#include "logger.h"

void logger_task(void *pvParameters){

    mpu6050_data_t data_0;  
    humidity_data_t data_1;
    rfid_data_t data_2;
    char uart_buffer[128];

    while (1){

        if (xQueueReceive(mpu6050Queue, &data_0,  0)){
            xSemaphoreTake(g_data_mutex, portMAX_DELAY);
            g_system_data.mpu = data_0;
            xSemaphoreGive(g_data_mutex);
        }
        if (xQueueReceive(DHT12Queue, &data_1, 0)){
            xSemaphoreTake(g_data_mutex, portMAX_DELAY);
            g_system_data.dht = data_1;
            xSemaphoreGive(g_data_mutex);
        }
        
        if (xQueueReceive(RFIDQueue, &data_2, 0)){
            xSemaphoreTake(g_data_mutex, portMAX_DELAY);
            g_system_data.rfid = data_2;
            xSemaphoreGive(g_data_mutex);
        }
        
        // printf("AX: %.2f AY: %.2f AZ: %.2f | "
        //        "T: %.2f H: %.2f | "
        //        "UID: %02X %02X %02X %02X\r",
        //        data_0.ax, data_0.ay, data_0.az,
        //        data_1.temp, data_1.humidity,
        //        data_2.uid[0], data_2.uid[1],
        //        data_2.uid[2], data_2.uid[3]);

        int len = sprintf(uart_buffer,
            "AX: %.2f AY: %.2f AZ: %.2f | "
            "T: %.2f H: %.2f | "
            "UID: %02X %02X %02X %02X\r\n",
            data_0.ax, data_0.ay, data_0.az,
            data_1.temp, data_1.humidity,
            data_2.uid[0], data_2.uid[1],
            data_2.uid[2], data_2.uid[3]);

        uart_write_bytes(UART_PORT_NUM, uart_buffer, len);

        fflush(stdout);
        vTaskDelay(pdMS_TO_TICKS(500));

    }
}

// void logger_task(void *pvParameters)
// {
//     printf("Logger task started");

//     while (1)
//     {
//         printf("Logger running...");
//         vTaskDelay(pdMS_TO_TICKS(1000));   // CRITICAL!
//     }
// }