#include "main.h"
#include "lib_task.h"
#include "lib_sync.h"
#include "esp_task_wdt.h"

using namespace std;


/* ---------------------- Config ---------------------- */
static bool debug_nn = false;

/* ---------------------- RTOS sync ---------------------- */
QueueHandle_t detect_queue;

static TaskHandle_t inference_task_handle = nullptr;


/**
 * @brief System initialization
 */
void setup()
{
    Init_System();

    Init_RTOS_Sync();

    // Create EventGroup for task synchronization
    if (!g_system_events)
    {
        g_system_events = xEventGroupCreate();
        if (!g_system_events)
        {
            Serial.println("[SYSTEM] Failed to create event group!");
            while (1)
                delay(1000);
        }
    }
    detect_queue = xQueueCreate(4, sizeof(DetectRequest));

    // Only start inference task (no network/OTA/MQTT/loadcell tasks)
    // Increase stack size for inference task to avoid TFLite stack overflows
    xTaskCreatePinnedToCore(Task_Inference, "TaskInference", 16384, NULL, 3, &inference_task_handle, 1);

    // Trigger one inference request at boot to run image.h sample batch.
    DetectRequest boot_request = {};
    if (xQueueSend(detect_queue, &boot_request, 0) != pdTRUE)
    {
        Serial.println("[SYSTEM] Failed to queue boot inference request");
    }
}

/**
 * @brief Main loop does nothing, all in tasks
 */
void loop()
{
    vTaskDelay(pdMS_TO_TICKS(10));
}

/**
 * @brief System initialization
 */
void Init_System(void)
{
    Serial.begin(115200);
}
