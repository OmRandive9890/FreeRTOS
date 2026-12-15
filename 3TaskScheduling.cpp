#include <Arduino.h>

// Select CPU core
#if CONFIG_FREERTOS_UNICORE
  static const BaseType_t app_cpu = 0;
#else
  static const BaseType_t app_cpu = 1;
#endif

// LED pin
static const int led_pin = LED_BUILTIN;

// Default blinking delay
static const int default_delay = 500;

// Queue handle
static QueueHandle_t delayQueue;

// Task 1: LED blinking task
void ledTask(void *parameter) {

  int blink_delay = default_delay;

  while (1) {

    // Check whether a new delay has arrived
    if (xQueueReceive(delayQueue, &blink_delay, 0) == pdTRUE) {
      Serial.print("Updated LED delay: ");
      Serial.print(blink_delay);
      Serial.println(" ms");
    }

    // Turn LED ON
    digitalWrite(led_pin, HIGH);
    vTaskDelay(pdMS_TO_TICKS(blink_delay));

    // Turn LED OFF
    digitalWrite(led_pin, LOW);
    vTaskDelay(pdMS_TO_TICKS(blink_delay));
  }
}


// Task 2: Read delay from Serial Monitor
void serialTask(void *parameter) {

  String input = "";

  while (1) {

    if (Serial.available() > 0) {

      char received = Serial.read();

      if (received == '\n' || received == '\r') {

        if (input.length() > 0) {

          int new_delay = input.toInt();

          if (new_delay >= 50 && new_delay <= 5000) {

            // Send new delay to LED task
            xQueueOverwrite(delayQueue, &new_delay);

            Serial.print("New delay received: ");
            Serial.print(new_delay);
            Serial.println(" ms");

          } else {
            Serial.println("Enter a value between 50 and 5000 ms");
          }

          input = "";
        }

      } else if (isDigit(received)) {
        input += received;
      }
    }

    vTaskDelay(pdMS_TO_TICKS(10));
  }
}


// Setup
void setup() {

  pinMode(led_pin, OUTPUT);

  Serial.begin(115200);

  delayQueue = xQueueCreate(1, sizeof(int));

  if (delayQueue == NULL) {
    Serial.println("Queue creation failed!");
    while (1);
  }

  Serial.println("ESP32 FreeRTOS LED Controller");
  Serial.println("Enter delay between 50 and 5000 ms:");

  // Create LED task
  xTaskCreatePinnedToCore(
    ledTask,
    "LED Task",
    2048,
    NULL,
    1,
    NULL,
    app_cpu
  );

  // Create Serial input task
  xTaskCreatePinnedToCore(
    serialTask,
    "Serial Task",
    2048,
    NULL,
    2,
    NULL,
    app_cpu
  );
}


void loop() {
  // FreeRTOS tasks handle everything
}
