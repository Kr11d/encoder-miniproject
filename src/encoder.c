#include "encoder.h"
#include "pins.h"
#include "driver/pulse_cnt.h"
#include "esp_timer.h"

#define COUNTS_PER_TICK  4
#define COUNT_LIMIT      1000
#define GLITCH_NS        1000
#define DEBOUNCE_MS      30
#define LONG_PRESS_MS    1000

static pcnt_unit_handle_t unit;

void encoder_init(void)
{
    pcnt_unit_config_t unit_cfg = {
        .low_limit = -COUNT_LIMIT,
        .high_limit = COUNT_LIMIT,
        .flags.accum_count = true,
    };
    ESP_ERROR_CHECK(pcnt_new_unit(&unit_cfg, &unit));

    pcnt_glitch_filter_config_t filter_cfg = { .max_glitch_ns = GLITCH_NS };
    ESP_ERROR_CHECK(pcnt_unit_set_glitch_filter(unit, &filter_cfg));

    pcnt_chan_config_t a_cfg = { .edge_gpio_num = ENCODER_CLK_GPIO, .level_gpio_num = ENCODER_DT_GPIO };
    pcnt_chan_config_t b_cfg = { .edge_gpio_num = ENCODER_DT_GPIO, .level_gpio_num = ENCODER_CLK_GPIO };
    pcnt_channel_handle_t chan_a, chan_b;
    ESP_ERROR_CHECK(pcnt_new_channel(unit, &a_cfg, &chan_a));
    ESP_ERROR_CHECK(pcnt_new_channel(unit, &b_cfg, &chan_b));

    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(chan_a, PCNT_CHANNEL_EDGE_ACTION_DECREASE, PCNT_CHANNEL_EDGE_ACTION_INCREASE));
    ESP_ERROR_CHECK(pcnt_channel_set_level_action(chan_a, PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE));
    ESP_ERROR_CHECK(pcnt_channel_set_edge_action(chan_b, PCNT_CHANNEL_EDGE_ACTION_INCREASE, PCNT_CHANNEL_EDGE_ACTION_DECREASE));
    ESP_ERROR_CHECK(pcnt_channel_set_level_action(chan_b, PCNT_CHANNEL_LEVEL_ACTION_KEEP, PCNT_CHANNEL_LEVEL_ACTION_INVERSE));

    // Точки на межах потрібні, щоб лічильник не обнулявся при переповненні
    ESP_ERROR_CHECK(pcnt_unit_add_watch_point(unit, COUNT_LIMIT));
    ESP_ERROR_CHECK(pcnt_unit_add_watch_point(unit, -COUNT_LIMIT));

    gpio_pullup_en(ENCODER_CLK_GPIO);
    gpio_pullup_en(ENCODER_DT_GPIO);

    ESP_ERROR_CHECK(pcnt_unit_enable(unit));
    ESP_ERROR_CHECK(pcnt_unit_clear_count(unit));
    ESP_ERROR_CHECK(pcnt_unit_start(unit));

    gpio_config_t button_cfg = {
        .pin_bit_mask = 1ULL << ENCODER_SW_GPIO,
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
    };
    gpio_config(&button_cfg);
}

int encoder_get_ticks(void)
{
    static int reported_count;

    int count;
    ESP_ERROR_CHECK(pcnt_unit_get_count(unit, &count));

    int ticks = (count - reported_count) / COUNTS_PER_TICK;
    reported_count += ticks * COUNTS_PER_TICK;
    return ticks;
}

button_event_t encoder_get_button(void)
{
    static bool was_pressed;
    static bool long_sent;
    static int64_t pressed_at_ms;

    bool pressed = gpio_get_level(ENCODER_SW_GPIO) == 0;
    int64_t held_ms = esp_timer_get_time() / 1000 - pressed_at_ms;
    button_event_t event = BUTTON_NONE;

    if (pressed && !was_pressed) {
        pressed_at_ms = esp_timer_get_time() / 1000;
        long_sent = false;
    } else if (pressed && !long_sent && held_ms >= LONG_PRESS_MS) {
        long_sent = true;
        event = BUTTON_LONG;
    } else if (!pressed && was_pressed && !long_sent && held_ms >= DEBOUNCE_MS) {
        event = BUTTON_CLICK;
    }

    was_pressed = pressed;
    return event;
}
