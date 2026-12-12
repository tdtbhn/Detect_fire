#include "rtos_utils.h"

SemaphoreHandle_t g_camera_mutex = nullptr;

void Init_RTOS_Sync()
{
    if (g_camera_mutex == nullptr)
    {
        g_camera_mutex = xSemaphoreCreateMutex();
    }
}
