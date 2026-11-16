#include "servo.h"
#include "pins.h"
#include "driver/ledc.h"

#define SERVO_MODE        LEDC_LOW_SPEED_MODE
#define SERVO_TIMER       LEDC_TIMER_0
#define SERVO_CHANNEL     LEDC_CHANNEL_0
#define SERVO_RESOLUTION  LEDC_TIMER_14_BIT
#define SERVO_FREQ_HZ     50
#define SERVO_PERIOD_US   (1000000 / SERVO_FREQ_HZ)
#define SERVO_MIN_US      500
#define SERVO_MAX_US      2500

void servo_init(void)
{
    ledc_timer_config_t timer_cfg = {
        .speed_mode = SERVO_MODE,
        .timer_num = SERVO_TIMER,
        .duty_resolution = SERVO_RESOLUTION,
        .freq_hz = SERVO_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer_cfg));

    ledc_channel_config_t channel_cfg = {
        .speed_mode = SERVO_MODE,
        .channel = SERVO_CHANNEL,
        .timer_sel = SERVO_TIMER,
        .gpio_num = SERVO_GPIO,
        .duty = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&channel_cfg));
}

void servo_set_angle(int deg)
{
    if (deg < SERVO_MIN_DEG) deg = SERVO_MIN_DEG;
    if (deg > SERVO_MAX_DEG) deg = SERVO_MAX_DEG;

    int pulse_us = SERVO_MIN_US + (deg - SERVO_MIN_DEG) * (SERVO_MAX_US - SERVO_MIN_US) / (SERVO_MAX_DEG - SERVO_MIN_DEG);
    uint32_t duty = (uint32_t)pulse_us * (1 << SERVO_RESOLUTION) / SERVO_PERIOD_US;

    ESP_ERROR_CHECK(ledc_set_duty(SERVO_MODE, SERVO_CHANNEL, duty));
    ESP_ERROR_CHECK(ledc_update_duty(SERVO_MODE, SERVO_CHANNEL));
}
