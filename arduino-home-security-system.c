#include "freertos/FreeRTOS.h" // FreeRTOS
#include "freertos/task.h" // Tasks
#include "driver/gpio.h" // GPIO
#include "esp_log.h" // Logging

#define PIR_GPIO GPIO_NUM_27 // PIR sensor input
#define BUZZER_GPIO GPIO_NUM_14 // Buzzer output
static const char *TAG = "SEC"; // Tag

void app_main(void) { // Entry
  gpio_set_direction(PIR_GPIO, GPIO_MODE_INPUT); // PIR input
  gpio_set_direction(BUZZER_GPIO, GPIO_MODE_OUTPUT); // Buzzer output
  ESP_LOGI(TAG, "Home security ready"); // Log
  while (true) { // Loop
    int motion = gpio_get_level(PIR_GPIO); // Read PIR
    gpio_set_level(BUZZER_GPIO, motion); // Drive buzzer
    vTaskDelay(pdMS_TO_TICKS(100)); // Poll delay
  } // End loop
} // End app_main

