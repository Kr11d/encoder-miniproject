#include "tasks.h"
#include "ldr.h"
#include "servo.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#define LIGHT_MIN_MV    50
#define LIGHT_MAX_MV    3000
#define ANGLE_MIN_DEG   10
#define ANGLE_MAX_DEG   170
#define LIGHT_LOOP_MS   100

static const char *TAG = "light";

static int map_range(int value, int in_min, int in_max, int out_min, int out_max)
{
    if (value < in_min) value = in_min;
    if (value > in_max) value = in_max;
    return out_min + (value - in_min) * (out_max - out_min) / (in_max - in_min);
}

void task_light_run(void)
{
    ldr_init();
    int angle = -1;

    while (1) {
        int mv = ldr_read_mv();
        int target = map_range(mv, LIGHT_MIN_MV, LIGHT_MAX_MV, ANGLE_MIN_DEG, ANGLE_MAX_DEG);

        if (target != angle) {
            angle = target;
            servo_set_angle(angle);
            ESP_LOGI(TAG, "%d mV -> %d deg", mv, angle);
        }

        vTaskDelay(pdMS_TO_TICKS(LIGHT_LOOP_MS));
    }
}
