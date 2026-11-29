#include "../display.h"
#include "../led.h"
#include "FreeRTOS.h"
#include "com.h"
#include "frtos.h"
#include "queue.h"
#include "task.h"
#include <stdio.h>
QueueHandle_t message_queue;
typedef enum { RECEIVE, SEND } communicationstates;
static communicationstates current = RECEIVE;
void test_task(void *pvParameters) {
  while (1) {
    // printf("Test task is running!\n");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void receive_task(void *pvParameters) {
  receive_message((QueueHandle_t)pvParameters);
}

void process_task(void *pvParameters) {
  char received_mes[MESSAGE_SIZE];
  while (1) {
    if (xQueueReceive(message_queue, received_mes, portMAX_DELAY) == pdPASS) {
      // printf("__Message from Queue:__ %s\n", received_mes);
      send_message(received_mes);
    }
  }
}

void com_state_machine(void *pvParameters) {
  char received_message[MESSAGE_SIZE];
  while (1) {
    switch (current) {
    case RECEIVE:
      if (receive_message(message_queue) == pdPASS) {
        // printf("__[TRANSITION] RECEIVE -> SEND__\n");
        current = SEND;
      }
      break;

    case SEND:
      if (xQueueReceive(message_queue, received_message, 0) == pdPASS) {
        // printf("__[STATE] Sending message:__ %s \n", received_message);
        if (!led_play_message(received_message)) {
          printf("__LED queue full; playback skipped__\n");
        }
        display_receive_message(received_message);
        send_message(received_message);
        current = RECEIVE;
        // printf("__[TRANSITION] RECEIVE -> SEND__\n", received_message);
      }
      break;
    }
    vTaskDelay(pdMS_TO_TICKS(1));
  }
}
