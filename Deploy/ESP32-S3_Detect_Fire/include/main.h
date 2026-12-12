#ifndef __MAIN__
#define __MAIN__

#include "lib_api.h"
#include <esp_heap_caps.h>
#include <esp_heap_task_info.h>
#include <esp32/spiram.h>
#include <algorithm>
#include <vector>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>
#include "rtos_utils.h"

// Re-export DetectRequest from API as alias for compatibility
typedef InferenceRequest DetectRequest;

// System initialization
void Init_System(void);

#endif