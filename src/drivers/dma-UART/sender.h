#ifndef SENDER_H
#define SENDER_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "driver/gpio.h"

#define UART_PORT_NUM UART_NUM_1
#define BUF_SIZE 1024
#define TX_PIN 17
#define RX_PIN 16

void uart_dma_init();
// void uart_send_task(void* arg);


#endif