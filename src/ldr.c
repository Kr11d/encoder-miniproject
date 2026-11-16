#include "ldr.h"
#include "pins.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"

#define LDR_ADC_UNIT   ADC_UNIT_1
#define LDR_ATTEN      ADC_ATTEN_DB_12
#define LDR_BITWIDTH   ADC_BITWIDTH_12

static adc_oneshot_unit_handle_t adc;
static adc_cali_handle_t cali;

void ldr_init(void)
{
    adc_oneshot_unit_init_cfg_t unit_cfg = { .unit_id = LDR_ADC_UNIT };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_cfg, &adc));

    adc_oneshot_chan_cfg_t chan_cfg = {
        .atten = LDR_ATTEN,
        .bitwidth = LDR_BITWIDTH,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc, LDR_ADC_CHANNEL, &chan_cfg));

    adc_cali_curve_fitting_config_t cali_cfg = {
        .unit_id = LDR_ADC_UNIT,
        .chan = LDR_ADC_CHANNEL,
        .atten = LDR_ATTEN,
        .bitwidth = LDR_BITWIDTH,
    };
    ESP_ERROR_CHECK(adc_cali_create_scheme_curve_fitting(&cali_cfg, &cali));
}

int ldr_read_mv(void)
{
    int raw, mv;
    ESP_ERROR_CHECK(adc_oneshot_read(adc, LDR_ADC_CHANNEL, &raw));
    ESP_ERROR_CHECK(adc_cali_raw_to_voltage(cali, raw, &mv));
    return mv;
}
