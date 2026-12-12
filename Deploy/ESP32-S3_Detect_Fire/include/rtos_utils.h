#ifndef RTOS_UTILS_H
#define RTOS_UTILS_H

#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>

extern SemaphoreHandle_t g_camera_mutex;

void Init_RTOS_Sync();

#endif // RTOS_UTILS_H
