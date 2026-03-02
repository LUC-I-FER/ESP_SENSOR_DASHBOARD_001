#include <Arduino.h>
#include "system/rtos_handles.h"
#include "system/data_types.h"
#include "task/logger.h"
#include "protocols/i2c_manager.h"
#include "drivers/dma-UART/sender.h"
// #include "web/network/wifi_manager.h"
// #include "web/webserver/web_server.h"

QueueHandle_t mpu6050Queue = NULL;
QueueHandle_t DHT12Queue = NULL;
QueueHandle_t RFIDQueue = NULL;

mpu6050_data_t latestData_0;
humidity_data_t latestData_1;
rfid_data_t latestData_2;


// ================= SETUP =================
void setup()
{
    Serial.begin(115200);
    delay(1000);  // allow serial monitor to attach

    Serial.println("\n===== SYSTEM BOOT START =====");

    Serial.println("[1] Init I2C...");
    i2c_master_init();
    Serial.println("[1] I2C OK");

    Serial.println("[2] Init Shared Data...");
    shared_data_init();
    Serial.println("[2] Shared Data OK");

    Serial.println("[3] Init UART Communication...");
    uart_dma_init();
    Serial.println("[3] UART Communication OK");

    Serial.println("[4] Creating Queues...");

    mpu6050Queue = xQueueCreate(1, sizeof(mpu6050_data_t));
    DHT12Queue   = xQueueCreate(1, sizeof(humidity_data_t));
    RFIDQueue    = xQueueCreate(1, sizeof(rfid_data_t));

    if (!mpu6050Queue || !DHT12Queue || !RFIDQueue)
    {
        Serial.println("[4] Queue Creation FAILED!");
        while (1);
    }

    Serial.println("[4] Queues OK");

    Serial.println("[4] Creating Tasks...");

    BaseType_t ret;

    ret = xTaskCreatePinnedToCore(mpu6050_task, "MPU Task", 4096, NULL, 2, NULL, 1);
    Serial.println(ret == pdPASS ? "MPU Task OK" : "MPU Task FAIL");

    ret = xTaskCreatePinnedToCore(dht_task, "DHT Task", 4096, NULL, 2, NULL, 1);
    Serial.println(ret == pdPASS ? "DHT Task OK" : "DHT Task FAIL");

    ret = xTaskCreatePinnedToCore(rfid_task, "RFID Task", 4096, NULL, 2, NULL, 1);
    Serial.println(ret == pdPASS ? "RFID Task OK" : "RFID Task FAIL");

    ret = xTaskCreatePinnedToCore(logger_task, "Logger Task", 4096, NULL, 1, NULL, 1);
    Serial.println(ret == pdPASS ? "Logger Task OK" : "Logger Task FAIL");

    Serial.println("[4] Tasks Created");

    // // Enable after system stable
    // Serial.println("[5] Starting WiFi...");
    // wifi_init();

    // Serial.println("[6] Starting Web Server...");
    // web_server_init();

    Serial.println("===== SYSTEM BOOT COMPLETE =====\n");
}

// ================= LOOP =================
void loop(){
    
}