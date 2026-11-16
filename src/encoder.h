#pragma once

typedef enum {
    BUTTON_NONE,
    BUTTON_CLICK,
    BUTTON_LONG,
} button_event_t;

void encoder_init(void);

// Кількість тіків від попереднього виклику, знак — напрямок
int encoder_get_ticks(void);

// Викликати в кожній ітерації циклу
button_event_t encoder_get_button(void);
