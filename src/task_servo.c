#include "tasks.h"
#include "encoder.h"
#include "servo.h"
#include "buzzer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#define STEP_COARSE_DEG  10
#define STEP_FINE_DEG    (STEP_COARSE_DEG / 2)
#define LIMIT_BEEP_HZ    2000
#define LIMIT_BEEP_MS    50

static const char *TAG = "servo";

void task_servo_run(void)
{
    int angle = SERVO_CENTER_DEG;
    int step = STEP_COARSE_DEG;
    servo_set_angle(angle);
    ESP_LOGI(TAG, "angle %d, step %d", angle, step);

    while (1) {
        int target = angle;

        switch (encoder_get_button()) {
        case BUTTON_CLICK:
            step = step == STEP_COARSE_DEG ? STEP_FINE_DEG : STEP_COARSE_DEG;
            ESP_LOGI(TAG, "step %d", step);
            break;
        case BUTTON_LONG:
            target = SERVO_CENTER_DEG;
            break;
        default:
            break;
        }

        int ticks = encoder_get_ticks();
        target += ticks * step;
        if (target < SERVO_MIN_DEG) target = SERVO_MIN_DEG;
        if (target > SERVO_MAX_DEG) target = SERVO_MAX_DEG;

        if (ticks != 0 && target == angle) {
            buzzer_beep(LIMIT_BEEP_HZ, LIMIT_BEEP_MS);
        } else if (target != angle) {
            angle = target;
            servo_set_angle(angle);
            ESP_LOGI(TAG, "angle %d", angle);
        }

        vTaskDelay(pdMS_TO_TICKS(LOOP_MS));
    }
}
