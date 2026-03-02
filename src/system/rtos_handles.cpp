#include "rtos_handles.h"

SemaphoreHandle_t g_data_mutex = NULL;
system_data_t g_system_data ;

void shared_data_init(){
    g_data_mutex = xSemaphoreCreateMutex();
}