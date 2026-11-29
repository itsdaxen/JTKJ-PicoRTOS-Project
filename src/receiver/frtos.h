#ifndef FRTOS_TASK_H
#define FRTOS_TASK_H

#include "FreeRTOS.h"
#include "queue.h"

extern QueueHandle_t message_queue;
extern QueueHandle_t led_queue;
extern QueueHandle_t oled_queue;

void com_state_machine(void *pvParameters);
void led_task(void *pvParameters);
void oled_task(void *pvParameters);
void hello_blink(const char *message);

#endif
