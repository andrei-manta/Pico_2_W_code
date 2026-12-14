#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

int main()
{
    stdio_init_all();
    while (!stdio_usb_connected()) sleep_ms(100);
    sleep_ms(500);

    adc_init();
    adc_set_temp_sensor_enabled(true);
    adc_select_input(4);

    while (true) {
        uint16_t raw = adc_read();
        float volts = raw * 3.3f / 4096;
        float temp = 27 - (volts - 0.706f) / 0.001721f;
        printf("raw %u, %.3f V, %.1f C\n", raw, volts, temp);
        sleep_ms(1000);
    }
}