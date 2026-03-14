#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "ring_buffer.h"
#include <stdio.h>

static const char *TAG = "MAIN_APP";
static const int BLINK_GPIO = 2;

static ring_buffer_t rb;

/**
 * @brief Producer task
 * Generates data and attempts to enqueue it into the ring buffer.
 */
static void producer_task(void *params) {
  uint8_t counter = 0;
  while (1) {
    if (ring_buffer_enqueue(&rb, counter)) {
      ESP_LOGI("PRODUCER", ">>> Enqueued value: %d", counter);
      counter++;
    } else {
      ESP_LOGW("PRODUCER", "!!! Buffer FULL - Failed to enqueue: %d", counter);
    }
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

/**
 * @brief Consumer task
 * Attempts to dequeue data from the ring buffer and processes it.
 */
static void consumer_task(void *params) {
  uint8_t received_data;
  while (1) {
    if (ring_buffer_dequeue(&rb, &received_data)) {
      ESP_LOGI("CONSUMER", "<<< Dequeued value: %d", received_data);
    } else {
      ESP_LOGW("CONSUMER", "??? Buffer EMPTY - Nothing to consume");
    }
    vTaskDelay(pdMS_TO_TICKS(1200));
  }
}

/**
 * @brief Heartbeat blink task
 * Provides visual feedback that the ESP32 is running.
 */
static void blink_task(void *params) {
  gpio_reset_pin(BLINK_GPIO);
  gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);

  while (1) {
    gpio_set_level(BLINK_GPIO, 1);
    vTaskDelay(pdMS_TO_TICKS(100));
    gpio_set_level(BLINK_GPIO, 0);
    vTaskDelay(pdMS_TO_TICKS(rand() % 5000));
  }
}

void app_main(void) {
  ESP_LOGI(TAG, "========================================");
  ESP_LOGI(TAG, "  Ring Buffer Producer-Consumer Demo    ");
  ESP_LOGI(TAG, "========================================");

  ring_buffer_init(&rb);

  // Producer runs every 500ms
  xTaskCreate(producer_task, "ProducerTask", 2048, NULL, 5, NULL);

  // Consumer runs every 1200ms (slower than producer to demonstrate buffer
  // filling)
  xTaskCreate(consumer_task, "ConsumerTask", 2048, NULL, 5, NULL);

  // Heartbeat LED
  xTaskCreate(blink_task, "BlinkTask", 1024, NULL, 1, NULL);

  ESP_LOGI(TAG, "Tasks started successfully.");
}
