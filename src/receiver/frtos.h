#ifndef FRTOS_TASK_H
#define FRTOS_TASK_H

#include "FreeRTOS.h"
#include "queue.h"

extern QueueHandle_t message_queue;

void com_state_machine(void *pvParameters);

#endif
