#include "freertos/FreeRTOS.h" // FreeRTOS
#include "freertos/task.h" // Tasks
#include "driver/gpio.h" // GPIO
#include "esp_log.h" // Logging

#define PIR_GPIO GPIO_NUM_27 // PIR sensor input
#define BUZZER_GPIO GPIO_NUM_14 // Buzzer output
#define STATUS_LED GPIO_NUM_2 // Status LED
static const char *TAG = "SEC"; // Tag

static void buzzer_beep_pattern(int repeats) { // Beep pattern on motion
  for (int i = 0; i < repeats; ++i) { // Repeat pattern
    gpio_set_level(BUZZER_GPIO, 1); // Buzzer ON
    vTaskDelay(pdMS_TO_TICKS(150)); // 150ms on
    gpio_set_level(BUZZER_GPIO, 0); // Buzzer OFF
    vTaskDelay(pdMS_TO_TICKS(300)); // 300ms off
  } // End repeats
}

void app_main(void) { // Entry
  gpio_set_direction(PIR_GPIO, GPIO_MODE_INPUT); // PIR input
  gpio_set_direction(BUZZER_GPIO, GPIO_MODE_OUTPUT); // Buzzer output
  gpio_set_direction(STATUS_LED, GPIO_MODE_OUTPUT); // Status LED output
  gpio_set_level(BUZZER_GPIO, 0); // Ensure buzzer off
  gpio_set_level(STATUS_LED, 0); // Ensure LED off
  ESP_LOGI(TAG, "Home security ready"); // Log
  while (true) { // Loop
    int motion = gpio_get_level(PIR_GPIO); // Read PIR
    if (motion) { // If motion detected
      gpio_set_level(STATUS_LED, 1); // Turn status LED ON
      buzzer_beep_pattern(2); // Beep twice
      ESP_LOGI(TAG, "Motion detected"); // Log event
    } else { // No motion
      gpio_set_level(STATUS_LED, 0); // Status LED OFF
      vTaskDelay(pdMS_TO_TICKS(100)); // Idle delay
    } // End motion check
  } // End loop
} // End app_main

