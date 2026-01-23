#include <Arduino.h>

#if CONFIG_FREERTOS_UNICORE
static const BaseType_t app_cpu = 0;
#else
static const BaseType_t app_cpu = 1;
#endif

// LED
static const int led_pin = GPIO_NUM_48;

static TaskHandle_t task_1 = NULL;
static TaskHandle_t task_2 = NULL;

QueueHandle_t queue;

// UART handle task
void startTask1(void* pvParameters) {
  while (1) {
    if (Serial.available() > 0) {
        String c = Serial.readStringUntil('\n');
        int queue_value = c.toInt();
        if (xQueueSend(queue, &queue_value, 0) == pdPASS) {
            Serial.println( "Sent to queue: " + String( queue_value ) );
        } else {
            Serial.println( "Failed to send to queue: " + String( queue_value ) );
        }
    }

    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

// blink LED Task
void startTask2(void* pvParameters) {
  int led_freq = 500;
  int received_val;

  while (1) {
    if (xQueueReceive(queue, &received_val, 0) == pdPASS) {
      led_freq = received_val; 
    }   
    digitalWrite(led_pin, HIGH);
    vTaskDelay(led_freq / portTICK_PERIOD_MS);
    digitalWrite(led_pin, LOW);
    vTaskDelay(led_freq / portTICK_PERIOD_MS);
  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  // wait a moment so we don't miss the Serial output
  vTaskDelay(1000);
  pinMode(led_pin, OUTPUT); // Initialize LED pin
  queue = xQueueCreate(5, sizeof(int));

  Serial.println();
  Serial.println("2 Tasks challenge demo");
  
  xTaskCreatePinnedToCore(startTask1,
                          "Task 1",
                          2048,
                          NULL,
                          1,
                          &task_1,
                          app_cpu
  );
  xTaskCreatePinnedToCore(startTask2,
                          "Task 2",
                          2048,
                          NULL,
                          1,
                          &task_2,
                          app_cpu
  );
}
void loop() {
  // put your main code here, to run repeatedly:
}