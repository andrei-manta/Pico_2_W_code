#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

int main()
{
    stdio_init_all();
    while (!stdio_usb_connected()) sleep_ms(100);
    sleep_ms(500);

    adc_init();
    for (int pin = 26; pin <= 28; pin++) adc_gpio_init(pin);

    while (true) {
        for (int ch = 0; ch < 3; ch++) {
            adc_select_input(ch);
            adc_read();

            uint16_t lo = 4095, hi = 0;
            for (int i = 0; i < 200; i++) {
                uint16_t v = adc_read();
                if (v < lo) lo = v;
                if (v > hi) hi = v;
                sleep_us(100);
            }
            printf("GP%d %s   ", 26 + ch, (hi - lo) > 100 ? "TOUCH" : "-");
        }
        printf("\n");
        sleep_ms(200);
    }
}