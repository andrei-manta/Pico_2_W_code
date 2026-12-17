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

    bool touched[3] = {false, false, false};
    int count[3] = {0, 0, 0};

    printf("ready\n");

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
            int swing = hi - lo;

            if (!touched[ch] && swing > 100) {
                touched[ch] = true;
                count[ch]++;
                printf("GP%d touched (count %d, swing %d)\n", 26 + ch, count[ch], swing);
            } else if (touched[ch] && swing < 50) {
                touched[ch] = false;
                printf("GP%d released\n", 26 + ch);
            }
        }
        sleep_ms(100);
    }
}