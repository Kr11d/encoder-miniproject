#include "tasks.h"
#include "encoder.h"
#include "servo.h"
#include "buzzer.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define CODE_LEN         4
#define MAX_ATTEMPTS     3
#define LOCK_CLOSED_DEG  0
#define LOCK_OPEN_DEG    90

static const int code[CODE_LEN] = { 1, 2, 3, 4 };

// Одна спроба: true, якщо код набрано правильно
static bool enter_code(void)
{
    int digits[CODE_LEN] = { 0 };
    int pos = 0;
    int dir = 0;

    while (1) {
        if (encoder_get_button() != BUTTON_NONE) {
            printf(" RESET\n");
            return false;
        }

        int ticks = encoder_get_ticks();
        while (ticks != 0) {
            int tick_dir = ticks > 0 ? 1 : -1;
            ticks -= tick_dir;

            if (tick_dir == dir) {
                digits[pos] = (digits[pos] + 1) % 10;
                printf("\b%d", digits[pos]);
                continue;
            }

            // Зміна напрямку підтверджує цифру, наступна починається з 0
            if (dir != 0) {
                pos++;
            }
            if (pos == CODE_LEN) {
                bool ok = memcmp(digits, code, sizeof(code)) == 0;
                printf(" %s\n", ok ? "OK" : "WRONG");
                return ok;
            }
            dir = tick_dir;
            printf("0");
        }

        fflush(stdout);
        vTaskDelay(pdMS_TO_TICKS(LOOP_MS));
    }
}

static void play_success(void)
{
    static const int notes[] = { 523, 659, 784, 1047 };
    for (int i = 0; i < 4; i++) {
        buzzer_beep(notes[i], 150);
    }
}

static void play_alarm(void)
{
    for (int i = 0; i < 10; i++) {
        buzzer_beep(1500, 200);
        buzzer_beep(1000, 200);
    }
}

void task_safe_run(void)
{
    servo_set_angle(LOCK_CLOSED_DEG);

    for (int attempt = 1; attempt <= MAX_ATTEMPTS; attempt++) {
        printf("Attempt %d/%d: ", attempt, MAX_ATTEMPTS);
        fflush(stdout);

        if (enter_code()) {
            servo_set_angle(LOCK_OPEN_DEG);
            printf("Unlocked\n");
            play_success();
            return;
        }
    }

    printf("Locked until reboot\n");
    play_alarm();
}
