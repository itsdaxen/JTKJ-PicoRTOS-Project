#include "display.h"
#include "hardware.h"
#include "tkjhat/sdk.h"
#include <string.h>

QueueHandle_t oled_queue;

static char last_message[MESSAGE_SIZE];

static void render_text(const char *text) {
  clear_display();

  size_t length = strlen(text);
  size_t curr = 0;
  int y = 0;

  while (curr < length && y + 8 < 64) {
    char line[22];
    size_t count = length - curr;

    // target only 21 bytes of text
    if (count > 21) {
      count = 21;
    }

    memcpy(line, text + curr, count);
    line[count] = '\0';

    write_text_xy(0, y, line);

    curr += count;
    y += 10;
  }
}

static void render_menu(MenuSelection selection) {
  clear_display();
  write_text_xy(0, 0, selection == TILT ? "> Tilt" : "  Tilt");
  write_text_xy(0, 16, selection == TAP ? "> Tap" : "  Tap");
  write_text_xy(
      0, 32, selection == LAST_MESSAGE ? "> Last message" : "  Last message");
}

void display_task(void *pvParameters) {
  (void)pvParameters;
  DisplayRequest request;

  xSemaphoreTake(i2c_mutex, portMAX_DELAY);
  init_display();
  xSemaphoreGive(i2c_mutex);

  while (1) {
    if (xQueueReceive(oled_queue, &request, portMAX_DELAY) == pdPASS) {
      xSemaphoreTake(i2c_mutex, portMAX_DELAY);
      switch (request.action) {
      case DISPLAY_TEXT:
        render_text(request.text);
        break;
      case DISPLAY_MENU:
        render_menu(request.selection);
        break;
      case DISPLAY_RECEIVED_MESSAGE:
        memcpy(last_message, request.text, sizeof(last_message));
        render_text(last_message[0] ? last_message : "No messages yet");
        break;
      case DISPLAY_LAST_MESSAGE:
        render_text(last_message[0] ? last_message : "No messages yet");
        break;
      }
      xSemaphoreGive(i2c_mutex);
    }
  }
}

void display_text(const char *text) {
  if (text == NULL) {
    return;
  }
  DisplayRequest request = {.action = DISPLAY_TEXT};
  strncpy(request.text, text, sizeof(request.text) - 1);
  request.text[sizeof(request.text) - 1] = '\0';
  xQueueSend(oled_queue, &request, portMAX_DELAY);
}

void display_menu(MenuSelection selection) {
  DisplayRequest request = {.action = DISPLAY_MENU, .selection = selection};
  xQueueSend(oled_queue, &request, portMAX_DELAY);
}

void display_last_message(void) {
  DisplayRequest request = {.action = DISPLAY_LAST_MESSAGE};
  xQueueSend(oled_queue, &request, portMAX_DELAY);
}

bool display_receive_message(const char *message) {
  if (message == NULL) {
    return false;
  }
  DisplayRequest request = {.action = DISPLAY_RECEIVED_MESSAGE};
  strncpy(request.text, message, sizeof(request.text) - 1);
  request.text[sizeof(request.text) - 1] = '\0';
  return xQueueSend(oled_queue, &request, 0) == pdPASS;
}
