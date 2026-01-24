#include <Arduino.h>
#include <stdlib.h>
#if CONFIG_FREERTOS_UNICORE
static const BaseType_t app_cpu = 0;
#else
static const BaseType_t app_cpu = 1;
#endif

// LED
static const int led_pin = GPIO_NUM_48;
static int led_delay = 500;   // milliseconds

static const uint8_t buf_len = 20;

void toggleLED(void* pvParameters) {
  while (1) {
    digitalWrite(led_pin, HIGH);
    vTaskDelay(led_delay / portTICK_PERIOD_MS);
    digitalWrite(led_pin, LOW);
    vTaskDelay(led_delay / portTICK_PERIOD_MS);
  }
}

void readSerial(void* pvParameters) {
  char c;
  char input_buf[buf_len];
  uint8_t idx = 0;

  memset(input_buf, 0, buf_len);

  while (1) {
    if (Serial.available() > 0) {
      c = Serial.read();
      if (c == '\n') {
        led_delay = atoi(input_buf);
        Serial.print("LED delay set to: ");
        Serial.println(led_delay);
        memset(input_buf, 0, buf_len);
        idx = 0;
      } else {
        if (idx < buf_len - 1) {
          input_buf[idx] = c;
          idx++;
        }
      }
    }
  }
}



void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  // wait a moment so we don't miss the Serial output
  vTaskDelay(1000);
  pinMode(led_pin, OUTPUT); // Initialize LED pin

  Serial.println("Multi-task LED DEMO");

  xTaskCreatePinnedToCore(
      toggleLED,          // Function to implement the task
      "LED Toggle Task",  // Name of the task
      2048,               // Stack size in words
      NULL,               // Task input parameter
      1,                  // Priority of the task
      NULL,               // Task handle
      app_cpu);          // Core where the task should run
  xTaskCreatePinnedToCore(
      readSerial,
      "Serial Read Task",
      2048,
      NULL,
      2,
      NULL,
      app_cpu);

  vTaskDelete(NULL);
}
void loop() {
  // put your main code here, to run repeatedly:
}