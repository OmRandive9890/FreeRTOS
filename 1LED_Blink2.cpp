// Use only core 1 for demo purposes
#if CONFIG_FREERTOS_UNICORE
  static const BaseType_t app_cpu = 0;
#else
  static const BaseType_t app_cpu = 1;
#endif

// LED rates in milliseconds
static const int rate_1 = 500;  // Slower blink (500 ms)
static const int rate_2 = 323;  // Faster, odd-timed blink (323 ms)

// Pins
static const int led_pin = LED_BUILTIN;

// Task 1: Blink LED at rate_1
void toggleLED_1(void *parameter) {
  while (1) {
    digitalWrite(led_pin, HIGH);
    vTaskDelay(rate_1 / portTICK_PERIOD_MS);
    digitalWrite(led_pin, LOW);
    vTaskDelay(rate_1 / portTICK_PERIOD_MS);
  }
}

// Task 2: Blink the SAME LED at rate_2
void toggleLED_2(void *parameter) {
  while (1) {
    digitalWrite(led_pin, HIGH);
    vTaskDelay(rate_2 / portTICK_PERIOD_MS);
    digitalWrite(led_pin, LOW);
    vTaskDelay(rate_2 / portTICK_PERIOD_MS);
  }
}

void setup() {
  // Configure pin
  pinMode(led_pin, OUTPUT);

  // Start Task 1
  xTaskCreatePinnedToCore(
    toggleLED_1,    // Function to be called
    "Toggle 1",     // Name of task
    1024,           // Stack size (bytes in ESP32)
    NULL,           // Parameter to pass
    1,              // Task priority
    NULL,           // Task handle
    app_cpu         // Run on one core
  );

  // Start Task 2
  xTaskCreatePinnedToCore(
    toggleLED_2,    // Function to be called
    "Toggle 2",     // Name of task
    1024,           // Stack size (bytes in ESP32)
    NULL,           // Parameter to pass
    1,              // Task priority
    NULL,           // Task handle
    app_cpu         // Run on one core
  );
}

void loop() {
  // Empty - FreeRTOS tasks handle everything
}