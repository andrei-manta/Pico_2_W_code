#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"

#define N_PINS 3
#define SAMPLES 200

static const uint pins[N_PINS] = {26, 27, 28};

static void measure(int ch, uint32_t *avg, uint16_t *swing)
{
    adc_select_input(ch);
    adc_read();

    uint16_t lo = 4095, hi = 0;
    uint32_t sum = 0;
    for (int i = 0; i < SAMPLES; i++) {
        uint16_t v = adc_read();
        if (v < lo) lo = v;
        if (v > hi) hi = v;
        sum += v;
        sleep_us(100);
    }
    *avg = sum / SAMPLES;
    *swing = hi - lo;
}

int main()
{
    stdio_init_all();
    while (!stdio_usb_connected()) sleep_ms(100);
    sleep_ms(500);

    adc_init();
    for (int i = 0; i < N_PINS; i++) adc_gpio_init(pins[i]);

    while (true) {
        uint16_t best_swing = 0;
        int best = -1;

        for (int ch = 0; ch < N_PINS; ch++) {
            uint32_t avg;
            uint16_t swing;
            measure(ch, &avg, &swing);
            printf("GP%u avg %4lu swing %4u   ", pins[ch], (unsigned long)avg, swing);
            if (swing > best_swing) {
                best_swing = swing;
                best = ch;
            }
        }
        if (best_swing > 100) printf("<- GP%u", pins[best]);
        printf("\n");
        sleep_ms(300);
    }
}