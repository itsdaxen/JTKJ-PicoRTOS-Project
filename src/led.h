#ifndef LED_H
#define LED_H

#include "FreeRTOS.h"
#include "queue.h"
#include "receiver/com.h"
#include <stdbool.h>

typedef enum { LED_MESSAGE, LED_SEND_CONFIRMATION } LedAction;

typedef struct {
  LedAction action;
  char text[MESSAGE_SIZE];
} LedRequest;

extern QueueHandle_t led_queue;

void led_task(void *pvParameters);
bool led_play_message(const char *message);
bool led_confirm_send(void);

#endif
