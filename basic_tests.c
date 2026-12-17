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
    bool long_reported[3] = {false, false, false};
    uint32_t since[3] = {0, 0, 0};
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
            uint32_t now = to_ms_since_boot(get_absolute_time());

            if (!touched[ch] && swing > 100) {
                touched[ch] = true;
                long_reported[ch] = false;
                since[ch] = now;
                count[ch]++;
                printf("%lu ms: GP%d touched (count %d)\n", (unsigned long)now, 26 + ch, count[ch]);
            } else if (touched[ch] && swing < 50) {
                touched[ch] = false;
                printf("%lu ms: GP%d released after %lu ms\n", (unsigned long)now, 26 + ch,
                       (unsigned long)(now - since[ch]));
            } else if (touched[ch] && !long_reported[ch] && now - since[ch] > 1000) {
                long_reported[ch] = true;
                printf("%lu ms: GP%d long press\n", (unsigned long)now, 26 + ch);
            }
        }
        sleep_ms(100);
    }
}