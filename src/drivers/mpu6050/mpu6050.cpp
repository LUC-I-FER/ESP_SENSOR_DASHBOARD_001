#include "mpu6050.h"
#include "driver/i2c.h"
#include "../../protocols/i2c_manager.h"

#define MPU6050_ADDR 0x68
#define MPU6050_PWR_MGMT_1 0x6B
#define MPU6050_ACCEL_XOUT_H 0x3B

extern i2c_port_t i2c_master_port;

void i2c_scan()
{
    for (uint8_t addr = 1; addr < 127; addr++)
    {
        if (i2c_master_write_to_device(i2c_master_port, addr, NULL, 0, 100 / portTICK_PERIOD_MS) == ESP_OK)
        {
            printf("Found device at 0x%X\n", addr);
        }
    }
}

bool mpu6050_init(void)
{
    printf("\n[MPU] Init Start\n");

    uint8_t data[2];
    data[0] = MPU6050_PWR_MGMT_1;
    data[1] = 0x00;

    esp_err_t ret = i2c_master_write_to_device(
        i2c_master_port,
        MPU6050_ADDR,
        data,
        2,
        pdMS_TO_TICKS(200)
    );

    if (ret != ESP_OK)
    {
        printf("[MPU] Init FAILED! Error: %d\n", ret);
        return false;
    }

    vTaskDelay(pdMS_TO_TICKS(100));

    printf("[MPU] Init SUCCESS\n");
    return true;
}

bool mpu6050_read(mpu6050_data_t *data)
{
    uint8_t buffer[14];

    uint8_t reg = MPU6050_ACCEL_XOUT_H;

    esp_err_t ret = i2c_master_write_read_device(
        i2c_master_port,
        MPU6050_ADDR,
        &reg,
        1,
        buffer,
        14,
        pdMS_TO_TICKS(100)
    );

    if (ret != ESP_OK){
        return false;
    }

    int16_t ax = (buffer[0] << 8) | buffer[1];
    int16_t ay = (buffer[2] << 8) | buffer[3];
    int16_t az = (buffer[4] << 8) | buffer[5];

    int16_t temp = (buffer[6] << 8) | buffer[7];

    int16_t gx = (buffer[8] << 8) | buffer[9];
    int16_t gy = (buffer[10] << 8) | buffer[11];
    int16_t gz = (buffer[12] << 8) | buffer[13];

    data->ax = ax / 16384.0f;
    data->ay = ay / 16384.0f;
    data->az = az / 16384.0f;

    data->gx = gx / 131.0f;
    data->gy = gy / 131.0f;
    data->gz = gz / 131.0f;

    data->temperature = (temp / 340.0f) + 36.53f;

    return true;
}