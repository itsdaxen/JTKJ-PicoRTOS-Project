#include "frtos.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "tkjhat/sdk.h"
#include <stdio.h>
#include "com.h"
#include "../hardware.h"
QueueHandle_t message_queue;
QueueHandle_t led_queue;
QueueHandle_t oled_queue;
typedef enum {
    RECEIVE,
    SEND
} communicationstates;
static communicationstates current = RECEIVE;
void test_task(void *pvParameters) {
    while (1)
    {
        // printf("Test task is running!\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }  
}

void led_task(void *pvParameters) {
    char received[MESSAGE_SIZE];
    while(1) {
        if (xQueueReceive(led_queue, received, portMAX_DELAY) == pdPASS) {
            printf("__LED received: %s__\n", received);
            hello_blink(received);
        }
    }
}

void hello_blink (const char *message) {
    int i = 0;
    while (message[i] != '\0')
    {
        if (message[i] == '.') {
            //For dots, the led will be 1s on
            set_led_status(true);
            vTaskDelay(pdMS_TO_TICKS(1000));
            set_led_status(false);
            if (message[i + 1] == '-' || message[i + 1] == '.') {
                vTaskDelay(pdMS_TO_TICKS(1000));
            }
        }
        else if (message[i] == '-') {
            //For dash, the led will be 3s on
            set_led_status(true);
            vTaskDelay(pdMS_TO_TICKS(3000));
            set_led_status(false);
            if (message[i + 1] == '-' || message[i + 1] == '.') {
                vTaskDelay(pdMS_TO_TICKS(1000));
            }
        }
        else if (message[i] == ' ') {
            if (message[i + 1] == ' ')  {
                if (message[i + 2] == '\0')  {
                    set_led_status(false);
                    break;
                }
                else {
                    set_led_status(false);
                    vTaskDelay(pdMS_TO_TICKS(7000));
                    i += 2;
                    continue;
                }
            }
            else {
                set_led_status(false);
                vTaskDelay(pdMS_TO_TICKS(3000));
            }
        }
        i++;
    }
    
}

void oled_task (void *pvParameters) {
    char display[MESSAGE_SIZE];
    printf("__Initializing OLED display__\n");
    while (1) {
        if (xQueueReceive(oled_queue, display, portMAX_DELAY) == pdPASS) {
            xSemaphoreTake(i2c_mutex, portMAX_DELAY);
            clear_display();
            write_text_xy(0, 0, display);
            write_text_xy(0, 16, "HELLO");
            xSemaphoreGive(i2c_mutex);
        }
    }
}
void receive_task(void *pvParameters) {
    receive_message((QueueHandle_t) pvParameters);
}

void process_task(void *pvParameters) {
    char received_mes[MESSAGE_SIZE];
    while(1) {
        if (xQueueReceive(message_queue, received_mes, portMAX_DELAY) == pdPASS) {
            // printf("__Message from Queue:__ %s\n", received_mes);
            send_message(received_mes);
        }
        if (xQueueReceive(led_queue, received_mes, portMAX_DELAY) == pdPASS) {
            
        }
    }
}

void com_state_machine(void *pvParameters) {
    char received_message[MESSAGE_SIZE];
    while (1) {
        switch (current)
        {
        case RECEIVE:
            if(receive_message(message_queue) == pdPASS) {
                // printf("__[TRANSITION] RECEIVE -> SEND__\n");
                current = SEND;
            }
            break;
        
        case SEND:
            if (xQueueReceive(message_queue, received_message, 0) == pdPASS) {
                // printf("__[STATE] Sending message:__ %s \n", received_message);
                xQueueSend(led_queue, received_message, 0);
                xQueueSend(oled_queue, received_message, 0);
                send_message(received_message);
                current = RECEIVE;
                // printf("__[TRANSITION] RECEIVE -> SEND__\n", received_message);
            }
            break;
        }
        vTaskDelay(pdMS_TO_TICKS(1));
    }
}
