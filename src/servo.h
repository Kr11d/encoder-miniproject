#pragma once

#define SERVO_MIN_DEG     0
#define SERVO_MAX_DEG     180
#define SERVO_CENTER_DEG  90

void servo_init(void);
void servo_set_angle(int deg);
