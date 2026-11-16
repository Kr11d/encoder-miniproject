#pragma once

void buzzer_init(void);

// Блокує виконання на час сигналу
void buzzer_beep(int freq_hz, int duration_ms);
