#ifndef __TASK__
#define __TASK__

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
#include "main.h"

/* ---------------------- External Variables ---------------------- */
extern QueueHandle_t detect_queue;
extern uint8_t *snapshot_buffer;

/**
 * @brief Task for running inference
 * Receives inference requests from queue and processes them
 */
void Task_Inference(void *pvParameters);

#endif // __TASK__