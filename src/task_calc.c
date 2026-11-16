#include "tasks.h"
#include "encoder.h"
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char operations[] = { '+', '-', '*', '/' };
#define OPERATION_COUNT ((int)sizeof(operations))

static void erase(int len)
{
    while (len-- > 0) {
        printf("\b \b");
    }
}

static int read_operand(void)
{
    int value = 0;
    int len = printf("%d", value);
    fflush(stdout);

    while (encoder_get_button() != BUTTON_CLICK) {
        int ticks = encoder_get_ticks();
        if (ticks != 0) {
            value += ticks;
            erase(len);
            len = printf("%d", value);
            fflush(stdout);
        }
        vTaskDelay(pdMS_TO_TICKS(LOOP_MS));
    }
    return value;
}

static char read_operation(void)
{
    int index = 0;
    printf(" %c", operations[index]);
    fflush(stdout);

    while (encoder_get_button() != BUTTON_CLICK) {
        int ticks = encoder_get_ticks();
        if (ticks != 0) {
            index = ((index + ticks) % OPERATION_COUNT + OPERATION_COUNT) % OPERATION_COUNT;
            printf("\b%c", operations[index]);
            fflush(stdout);
        }
        vTaskDelay(pdMS_TO_TICKS(LOOP_MS));
    }
    printf(" ");
    return operations[index];
}

void task_calc_run(void)
{
    while (1) {
        int a = read_operand();
        char operation = read_operation();
        int b = read_operand();

        if (operation == '/' && b == 0) {
            printf(" = division by zero\n");
            continue;
        }

        int result = 0;
        switch (operation) {
        case '+': result = a + b; break;
        case '-': result = a - b; break;
        case '*': result = a * b; break;
        case '/': result = a / b; break;
        }
        printf(" = %d\n", result);
    }
}
