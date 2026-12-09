#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "pico/stdlib.h"

#define OUT_PIN 14
#define IN_PIN  15

static uint32_t test_pattern(volatile uint32_t *buf, size_t n, uint32_t pat)
{
    uint32_t bad = 0;
    for (size_t i = 0; i < n; i++) buf[i] = pat;
    for (size_t i = 0; i < n; i++) if (buf[i] != pat) bad++;
    return bad;
}

static void memory_test(size_t bytes)
{
    volatile uint32_t *buf = malloc(bytes);
    if (!buf) {
        printf("malloc failed\n");
        return;
    }
    printf("testing %u bytes at %p\n", (unsigned)bytes, (void *)buf);

    const uint32_t patterns[] = {0x00000000, 0xFFFFFFFF, 0xAAAAAAAA, 0x55555555};
    uint32_t total_bad = 0;

    for (size_t p = 0; p < sizeof(patterns) / sizeof(patterns[0]); p++) {
        uint64_t t0 = time_us_64();
        uint32_t bad = test_pattern(buf, bytes / 4, patterns[p]);
        printf("0x%08lX: %lu bad, %lu us\n", (unsigned long)patterns[p],
               (unsigned long)bad, (unsigned long)(time_us_64() - t0));
        total_bad += bad;
    }
    printf("memory test: %s\n", total_bad ? "FAIL" : "PASS");
    free((void *)buf);
}

static void pull_test(void)
{
    gpio_init(IN_PIN);
    gpio_set_dir(IN_PIN, GPIO_IN);

    gpio_disable_pulls(IN_PIN);
    sleep_ms(1);
    printf("no pull: %d  ", gpio_get(IN_PIN));

    gpio_pull_up(IN_PIN);
    sleep_ms(1);
    printf("pull-up: %d  ", gpio_get(IN_PIN));

    gpio_pull_down(IN_PIN);
    sleep_ms(1);
    printf("pull-down: %d\n", gpio_get(IN_PIN));
}

int main()
{
    stdio_init_all();
    while (!stdio_usb_connected()) sleep_ms(100);
    sleep_ms(500);

    printf("chip: %s\n", PICO_RP2350 ? "RP2350" : "RP2040");
    memory_test(64 * 1024);

    for (int i = 0; i < 3; i++) {
        pull_test();
        sleep_ms(1000);
    }

    printf("connect GP%d to GP%d now\n", OUT_PIN, IN_PIN);
    sleep_ms(5000);

    gpio_init(OUT_PIN);
    gpio_set_dir(OUT_PIN, GPIO_OUT);
    gpio_disable_pulls(IN_PIN);

    while (true) {
        for (int level = 0; level < 2; level++) {
            gpio_put(OUT_PIN, level);
            sleep_us(10);
            printf("wrote %d, read %d\n", level, gpio_get(IN_PIN));
        }
        sleep_ms(1000);
    }
}