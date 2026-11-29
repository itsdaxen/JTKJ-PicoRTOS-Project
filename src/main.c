#include "display.h"
#include "hardware.h"
#include "input/input.h"
#include "receiver/com.h"
#include "receiver/frtos.h"
#include "tkjhat/sdk.h"
#include <FreeRTOS.h>
#include <stdio.h>
#include <task.h>

#define DEFAULT_STACK_SIZE 2048

SemaphoreHandle_t i2c_mutex;

int main() {

  stdio_init_all();

  init_hat_sdk();
  sleep_ms(300); // Wait some time so initialization of USB and hat is done.

  init_button1();
  init_button2();
  init_led();
  set_led_status(false);

  i2c_mutex = xSemaphoreCreateMutex();
  message_queue = xQueueCreate(5, MESSAGE_SIZE);
  led_queue = xQueueCreate(5, MESSAGE_SIZE);
  oled_queue = xQueueCreate(5, sizeof(DisplayRequest));
  if (i2c_mutex == NULL) {
    printf("__I2C mutex creation failed__\n");
    return 0;
  }
  if (message_queue == NULL) {
    printf("__Message queue initialization failed!__\n");
    return 0;
  }
  if (led_queue == NULL) {
    printf("__LED queue initialization failed!__\n");
    return 0;
  }
  if (oled_queue == NULL) {
    printf("__OLED queue initialization failed!__\n");
    return 0;
  }

  // Create the tasks with xTaskCreate
  if (xTaskCreate(input_task, "input", DEFAULT_STACK_SIZE, NULL, 2, NULL) !=
      pdPASS) {
    printf("__Input task initialization failed!__\n");
    return 0;
  }
  if (xTaskCreate(led_task, "Led task", DEFAULT_STACK_SIZE, NULL, 1, NULL) !=
      pdPASS) {
    printf("__LED task initialization failed!__\n");
    return 0;
  }
  if (xTaskCreate(display_task, "Display task", DEFAULT_STACK_SIZE, NULL, 1,
                  NULL) != pdPASS) {
    printf("__OLED task initialization failed!__\n");
    return 0;
  }
  if (xTaskCreate(com_state_machine, "Communication 2 state machine",
                  DEFAULT_STACK_SIZE, NULL, 1, NULL) != pdPASS) {
    printf("__Com task initialization failed!__\n");
    return 0;
  }

  // Start the scheduler (never returns)
  vTaskStartScheduler();

  // Never reach this line.
  return 0;
}
