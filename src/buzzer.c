#include "buzzer.h"
#include "pins.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"

#define BUZZER_MODE        LEDC_LOW_SPEED_MODE
#define BUZZER_TIMER       LEDC_TIMER_1   // окремий від серво, бо змінюється частота
#define BUZZER_CHANNEL     LEDC_CHANNEL_1
#define BUZZER_RESOLUTION  LEDC_TIMER_10_BIT
#define BUZZER_DUTY        (1 << (BUZZER_RESOLUTION - 1))

void buzzer_init(void)
{
    ledc_timer_config_t timer_cfg = {
        .speed_mode = BUZZER_MODE,
        .timer_num = BUZZER_TIMER,
        .duty_resolution = BUZZER_RESOLUTION,
        .freq_hz = 1000,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer_cfg));

    ledc_channel_config_t channel_cfg = {
        .speed_mode = BUZZER_MODE,
        .channel = BUZZER_CHANNEL,
        .timer_sel = BUZZER_TIMER,
        .gpio_num = BUZZER_GPIO,
        .duty = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&channel_cfg));
}

static void set_duty(uint32_t duty)
{
    ESP_ERROR_CHECK(ledc_set_duty(BUZZER_MODE, BUZZER_CHANNEL, duty));
    ESP_ERROR_CHECK(ledc_update_duty(BUZZER_MODE, BUZZER_CHANNEL));
}

void buzzer_beep(int freq_hz, int duration_ms)
{
    ESP_ERROR_CHECK(ledc_set_freq(BUZZER_MODE, BUZZER_TIMER, freq_hz));
    set_duty(BUZZER_DUTY);
    vTaskDelay(pdMS_TO_TICKS(duration_ms));
    set_duty(0);
}
