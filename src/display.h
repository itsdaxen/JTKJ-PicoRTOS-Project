#ifndef DISPLAY_H
#define DISPLAY_H

#include "FreeRTOS.h"
#include "com/com.h"
#include "input/menu.h"
#include "queue.h"
#include <stdbool.h>

typedef enum {
  DISPLAY_TEXT,
  DISPLAY_MENU,
  DISPLAY_LAST_MESSAGE,
  DISPLAY_RECEIVED_MESSAGE
} DisplayAction;

typedef struct {
  DisplayAction action;
  MenuSelection selection;
  char text[MESSAGE_SIZE];
} DisplayRequest;

extern QueueHandle_t oled_queue;

void display_task(void *pvParameters);

void display_text(const char *text);
void display_menu(MenuSelection selection);
void display_last_message(void);
bool display_receive_message(const char *message);

#endif
