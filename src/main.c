#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "tasks.h"
#include "encoder.h"
#include "servo.h"
#include "buzzer.h"

static const struct {
    const char *name;
    void (*run)(void);
} tasks[] = {
    { "servo", task_servo_run },
    { "safe",  task_safe_run },
    { "calc",  task_calc_run },
    { "light", task_light_run },
};
#define TASK_COUNT ((int)(sizeof(tasks) / sizeof(tasks[0])))

void app_main(void)
{
    encoder_init();
    servo_init();
    buzzer_init();

    // Вибір завдання: обертання — перемикання, натискання — запуск
    int index = 0;
    printf("Task: %-5s", tasks[index].name);
    fflush(stdout);

    while (encoder_get_button() != BUTTON_CLICK) {
        int ticks = encoder_get_ticks();
        if (ticks != 0) {
            index = ((index + ticks) % TASK_COUNT + TASK_COUNT) % TASK_COUNT;
            printf("\rTask: %-5s", tasks[index].name);
            fflush(stdout);
        }
        vTaskDelay(pdMS_TO_TICKS(LOOP_MS));
    }
    printf("\n");

    tasks[index].run();
}
