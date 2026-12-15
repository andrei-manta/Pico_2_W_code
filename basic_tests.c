#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

int main()
{
    stdio_init_all();
    while (!stdio_usb_connected()) sleep_ms(100);
    sleep_ms(500);

    adc_init();
    adc_gpio_init(26);
    adc_select_input(0);

    while (true) {
        uint16_t lo = 4095, hi = 0;
        uint32_t sum = 0;

        for (int i = 0; i < 200; i++) {
            uint16_t v = adc_read();
            if (v < lo) lo = v;
            if (v > hi) hi = v;
            sum += v;
            sleep_us(100);
        }

        printf("avg %4lu  min %4u  max %4u  swing %4u\n",
               (unsigned long)(sum / 200), lo, hi, hi - lo);
        sleep_ms(300);
    }
}