#pragma once

#include "driver/gpio.h"
#include "hal/adc_types.h"

#define ENCODER_CLK_GPIO  GPIO_NUM_26
#define ENCODER_DT_GPIO   GPIO_NUM_48
#define ENCODER_SW_GPIO   GPIO_NUM_47
#define SERVO_GPIO        GPIO_NUM_45
#define BUZZER_GPIO       GPIO_NUM_46
#define LDR_ADC_CHANNEL   ADC_CHANNEL_2   // GPIO3
