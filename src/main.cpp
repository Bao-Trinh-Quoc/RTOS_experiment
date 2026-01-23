#include <Arduino.h>

#if CONFIG_FREERTOS_UNICORE
static const BaseType_t app_cpu = 0;
#else
static const BaseType_t app_cpu = 1;
#endif

const char msg[] = "Hello, FreeRTOS on Arduino!";

static TaskHandle_t task_1 = NULL;
static TaskHandle_t task_2 = NULL;

void startTask1(void* pvParameters) {
  int msg_len = strlen(msg);

  while (1) {
    Serial.println();
    
    for (int i = 0; i < msg_len; i++) {
      Serial.print(msg[i]);
      vTaskDelay(20 / portTICK_PERIOD_MS);
    }

    Serial.println();
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

void startTask2(void* pvParameters) {
  while (1) {
    Serial.print('*');
    vTaskDelay(100 / portTICK_PERIOD_MS);
  }
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(300);

  // wait a moment so we don't miss the Serial output
  vTaskDelay(1000);
  Serial.println();
  Serial.println("FreeRTOS Task");
  
  xTaskCreatePinnedToCore(startTask1,
                          "Task 1",
                          1024,
                          NULL,
                          1,
                          &task_1,
                          app_cpu
  );
  xTaskCreatePinnedToCore(startTask2,
                          "Task 2",
                          1024,
                          NULL,
                          2,
                          &task_2,
                          app_cpu
  );
}

void loop() {
  // put your main code here, to run repeatedly:
  for (int i = 0; i < 5; i++) {
    vTaskSuspend(task_2);
    vTaskDelay(2000 / portTICK_PERIOD_MS);
    vTaskResume(task_2);
    vTaskDelay(2000 / portTICK_PERIOD_MS);
  }

  if (task_1 != NULL) {
    vTaskDelete(task_1);
    task_1 = NULL;
  }
}

