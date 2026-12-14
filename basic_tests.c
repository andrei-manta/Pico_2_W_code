#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

#define SAMPLES 64

static float to_celsius(float raw)
{
    float volts = raw * 3.3f / 4096;
    return 27 - (volts - 0.706f) / 0.001721f;
}

int main()
{
    stdio_init_all();
    while (!stdio_usb_connected()) sleep_ms(100);
    sleep_ms(500);

    adc_init();
    adc_set_temp_sensor_enabled(true);
    adc_select_input(ADC_TEMPERATURE_CHANNEL_NUM);

    float min = 1000, max = -1000;

    while (true) {
        uint16_t single = adc_read();

        uint32_t sum = 0;
        for (int i = 0; i < SAMPLES; i++) sum += adc_read();
        float avg = (float)sum / SAMPLES;

        float t = to_celsius(avg);
        if (t < min) min = t;
        if (t > max) max = t;

        printf("single %.1f C, averaged %.2f C, min %.2f, max %.2f\n",
               to_celsius(single), t, min, max);
        sleep_ms(1000);
    }
}