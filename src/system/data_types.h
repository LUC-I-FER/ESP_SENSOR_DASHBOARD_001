#ifndef DATA_TYPES_H
#define DATA_TYPES_H

typedef struct {
    float temperature;
    float humidity;
    float gas_level;
    float accel_x;
    float accel_y;
    float accel_z;
} sensor_data_t;

typedef struct {
    float ax;
    float ay;
    float az;

    float gx;
    float gy;
    float gz;

    float temperature;
} mpu6050_data_t;

typedef struct {
    float temp;
    float humidity;
} humidity_data_t;

typedef struct {
    uint8_t uid[5];
} rfid_data_t;

typedef struct {
    mpu6050_data_t mpu;
    humidity_data_t dht;
    rfid_data_t rfid;
} system_data_t;

#endif