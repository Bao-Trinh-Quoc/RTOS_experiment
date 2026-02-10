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

// defined as volatile to prevent optimization issues in interrupt context
volatile int interrupt_counter = 0;

int total_interrupt_counter = 0;

hw_timer_t* timer = NULL;

portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

void IRAM_ATTR onTimer() {
  portENTER_CRITICAL(&timerMux);
  interrupt_counter++;
  portEXIT_CRITICAL(&timerMux);
}
void setup() {

  // Configure Serial
  Serial.begin(115200);

  // Configure LED
  pinMode(led_pin, OUTPUT);

  timer = timerBegin(0, 80, true); // Timer 0, prescaler 80, count up
  timerAttachInterrupt(timer, &onTimer, true);
  timerAlarmWrite(timer, 1000000, true);
  timerAlarmEnable(timer);
}

void loop() {
  if (interrupt_counter > 0) {
    Serial.print("Interrupt counter: ");
    Serial.println(interrupt_counter);
    portENTER_CRITICAL(&timerMux);
    interrupt_counter--; 
    portEXIT_CRITICAL(&timerMux);

    total_interrupt_counter++;

    Serial.print("Total number of interrupts: ");
    Serial.println(total_interrupt_counter);

  }
}