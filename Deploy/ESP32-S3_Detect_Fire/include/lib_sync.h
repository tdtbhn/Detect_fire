#ifndef SYNC_H
#define SYNC_H

#include <freertos/FreeRTOS.h>
#include <freertos/event_groups.h>

// System event bits for task synchronization
#define EVT_WIFI_READY (1 << 0)  // WiFi connected
#define EVT_MQTT_READY (1 << 1)  // MQTT broker connected
#define EVT_OTA_ACTIVE (1 << 2)  // OTA update in progress
#define EVT_FORCE_RESET (1 << 3) // Force reset scale state (from app "done" command)

// Global event group handle (defined in task.cpp)
extern EventGroupHandle_t g_system_events;

#endif // SYNC_H
