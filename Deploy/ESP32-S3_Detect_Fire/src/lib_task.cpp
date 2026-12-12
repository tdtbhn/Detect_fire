#include "lib_task.h"
#include "lib_sync.h"

// Global event group for task synchronization
EventGroupHandle_t g_system_events = nullptr;

/**
 * @brief Task inference
 * Simplified: waits for detect_queue and runs inference
 */
void Task_Inference(void *pvParameters)
{
    DetectRequest inference_request;
    (void)pvParameters;

    while (1)
    {
        if (xQueueReceive(detect_queue, &inference_request, portMAX_DELAY) == pdTRUE)
        {
            (void)inference_request;

            // Run fixed validation batch from image.h (Fire/Open/Close)
            Run_Inference_ImageH_Samples();
        }
    }
}
