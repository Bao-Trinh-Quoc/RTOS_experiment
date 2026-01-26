#include <Arduino.h>
#include <stdlib.h>
#if CONFIG_FREERTOS_UNICORE
static const BaseType_t app_cpu = 0;
#else
static const BaseType_t app_cpu = 1;
#endif

// LED
static const int led_pin = GPIO_NUM_48;

struct BlinkMessages {
  char messages[20];
  int count;
};
QueueHandle_t queue1; 
QueueHandle_t queue2;

// role of task specified in requirement.md
void task_A(void *pvParameters) {
  char buffers[64];
  int buffer_index = 0;
  BlinkMessages receving;
  uint32_t delay_val = 0;

  while (1) {
    // check queue 2
    if (xQueueReceive(queue2, &receving, 0) == pdPASS) {
      Serial.printf("Task A received message: %s Count: %d\n", receving.messages, receving.count);
    }

    // read from Serial
    while (Serial.available() > 0) {
      char c = Serial.read();

      if (c == '\n' || c == '\r') {
        buffers[buffer_index] = '\0';

        if (sscanf(buffers, "delay %u", &delay_val) == 1) {
          Serial.printf("Task A sending delay value: %u ms to Task B\n", delay_val);
          xQueueSend(queue1, &delay_val, 0);
        }

        buffer_index = 0; // reset buffer
      }
      else {
        if (buffer_index < sizeof(buffers) - 1) {
          buffers[buffer_index++] = c;
        }
      }
    }

    // tiny delay to let other tasks run
    vTaskDelay(10 / portTICK_PERIOD_MS);
  }
}

void task_B(void *pvParameters) {
  uint32_t delay_ms = 1000;
  TickType_t xLastWakeTime = xTaskGetTickCount();
  int blink_count = 0;

  while (1) {
    if (xQueueReceive(queue1, &delay_ms, 0) == pdPASS) {
      // update delay and reset timing ref
      Serial.printf("Task B received new delay value: %u ms\n", delay_ms);
      xLastWakeTime = xTaskGetTickCount();
    }

    // Toggle LED
    digitalWrite(led_pin, !digitalRead(led_pin));
    blink_count++;

    if (blink_count >= 200) { // 100 full cycles
      struct BlinkMessages msg;
      snprintf(msg.messages, sizeof(msg.messages), "Blinked");
      msg.count += blink_count / 2;
      xQueueSend(queue2, &msg, 0);
      blink_count = 0;
    }
    xTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(delay_ms));
  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  // wait a moment so we don't miss the Serial output
  vTaskDelay(1000);
  pinMode(led_pin, OUTPUT); // Initialize LED pin
  queue1 = xQueueCreate(5, sizeof(uint32_t));
  queue2 = xQueueCreate(5, sizeof(struct BlinkMessages));

  Serial.println("Queue demo");

  xTaskCreatePinnedToCore(
    task_A,          // Task function
    "Task A",       // Name of task
    4096,           // Stack size
    NULL,           // Parameter of the task
    1,              // Priority of the task
    NULL,           // Task handle
    app_cpu);      // Core where the task should run

  xTaskCreatePinnedToCore(
    task_B,          // Task function
    "Task B",       // Name of task
    4096,           // Stack size
    NULL,           // Parameter of the task
    1,              // Priority of the task
    NULL,           // Task handle
    app_cpu);      // Core where the task should run
}
void loop() {
  // put your main code here, to run repeatedly:
}