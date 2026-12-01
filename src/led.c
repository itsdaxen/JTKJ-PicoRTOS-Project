#include "led.h"
#include "FreeRTOS.h"
#include "tkjhat/sdk.h"
#include <string.h>
#include <task.h>

#define SEND_LED_MS 200
#define SEND_LED_PULSES 3

QueueHandle_t led_queue;

static void hello_blink(const char *message) {
  int i = 0;
  while (message[i] != '\0') {
    if (message[i] == '.') {
      // For dots, the led will be 1s on
      set_led_status(true);
      vTaskDelay(pdMS_TO_TICKS(1000));
      set_led_status(false);
      if (message[i + 1] == '-' || message[i + 1] == '.') {
        vTaskDelay(pdMS_TO_TICKS(1000));
      }
    } else if (message[i] == '-') {
      // For dash, the led will be 3s on
      set_led_status(true);
      vTaskDelay(pdMS_TO_TICKS(3000));
      set_led_status(false);
      if (message[i + 1] == '-' || message[i + 1] == '.') {
        vTaskDelay(pdMS_TO_TICKS(1000));
      }
    } else if (message[i] == ' ') {
      if (message[i + 1] == ' ') {
        if (message[i + 2] == '\0') {
          set_led_status(false);
          break;
        } else {
          set_led_status(false);
          vTaskDelay(pdMS_TO_TICKS(7000));
          i += 2;
          continue;
        }
      } else {
        set_led_status(false);
        vTaskDelay(pdMS_TO_TICKS(3000));
      }
    }
    i++;
  }
  set_led_status(false);
}

static void blink_send_confirmation(void) {
  for (int pulse = 0; pulse < SEND_LED_PULSES; ++pulse) {
    set_led_status(true);
    vTaskDelay(pdMS_TO_TICKS(SEND_LED_MS));
    set_led_status(false);
    vTaskDelay(pdMS_TO_TICKS(SEND_LED_MS));
  }
}

void led_task(void *pvParameters) {
  (void)pvParameters;
  LedRequest request;

  init_led();
  set_led_status(false);

  while (1) {
    if (xQueueReceive(led_queue, &request, portMAX_DELAY) == pdPASS) {
      switch (request.action) {
      case LED_MESSAGE:
        hello_blink(request.text);
        break;
      case LED_SEND_CONFIRMATION:
        blink_send_confirmation();
        break;
      }
    }
  }
}

bool led_play_message(const char *message) {
  if (message == NULL) {
    return false;
  }
  LedRequest request = {.action = LED_MESSAGE};
  strncpy(request.text, message, sizeof(request.text) - 1);
  request.text[sizeof(request.text) - 1] = '\0';
  return xQueueSend(led_queue, &request, 0) == pdPASS;
}

bool led_confirm_send(void) {
  LedRequest request = {.action = LED_SEND_CONFIRMATION};
  return xQueueSend(led_queue, &request, 0) == pdPASS;
}
