#include <Arduino.h>
#include <stdlib.h>
#include "timers.h"
#if CONFIG_FREERTOS_UNICORE
static const BaseType_t app_cpu = 0;
#else
static const BaseType_t app_cpu = 1;
#endif

// LED
static const int led_pin = GPIO_NUM_48;

TimerHandle_t xAutoDimtimer;

void timerCallback(TimerHandle_t xTimer) {
  digitalWrite(led_pin, LOW);
}

void readSerialTask(void * pvParameters) {
  while (1) {
    if (Serial.available()) {
      int c = Serial.read();
      Serial.write(c);

      digitalWrite(led_pin, HIGH);
      xTimerStart(xAutoDimtimer, 0);
    }
    vTaskDelay(10 / portTICK_PERIOD_MS);
  }

}

void setup() {

  // Configure Serial
  Serial.begin(115200);

  // Configure LED
  pinMode(led_pin, OUTPUT);

  // Wait a moment to start (so we don't miss Serial output)
  vTaskDelay(1000 / portTICK_PERIOD_MS);
  Serial.println();
  Serial.println("---FreeRTOS---");  

  // Create a task to read Serial input
  xTaskCreatePinnedToCore(
    readSerialTask,
    "ReadSerial",
    2048,
    NULL,
    1,
    NULL,
    app_cpu
  );

  xAutoDimtimer = xTimerCreate(
    "AutoDim",
    pdMS_TO_TICKS(5000),
    pdFALSE,
    ( void * ) 0,
    timerCallback
  );

  xTimerStart(xAutoDimtimer, 0);
}

void loop() {
}