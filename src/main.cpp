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
QueueHandle_t queue1 = xQueueCreate(5, sizeof(uint32_t));
QueueHandle_t queue2 = xQueueCreate(5, sizeof(struct BlinkMessages));

// role of task specified in requirement.md
void task_A(void *pvParameters) {

}

void task_B(void *pvParameters) {
  uint32_t delay_ms = 1000;
  TickType_t xLastWakeTime = xTaskGetTickCount();
  int blink_count = 0;

  while (1) {
    if (xQueueReceive(queue1, &delay_ms, 0) == pdPASS) {
      // update delay here
    }

    // Toggle LED
    digitalWrite(led_pin, !digitalRead(led_pin));
    blink_count++;

    if (blink_count >= 200) { // 100 full cycles
      struct BlinkMessages msg;
      snprintf(msg.messages, sizeof(msg.messages), "Blinked");
      msg.count = blink_count / 2;
      xQueueSend(queue2, &msg, 0);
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


  Serial.println("Queue demo");

}
void loop() {
  // put your main code here, to run repeatedly:
}