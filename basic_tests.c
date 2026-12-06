#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "pico/stdlib.h"

// Writes pattern to every word, reads every word back,
// and returns how many words did not match
static uint32_t test_pattern(volatile uint32_t *buf, size_t n_words, uint32_t pattern)
{
    uint32_t bad = 0;

    for (size_t i = 0; i < n_words; i++) {
        buf[i] = pattern;
    }
    for (size_t i = 0; i < n_words; i++) {
        if (buf[i] != pattern) {
            bad++;
        }
    }
    return bad;
}

int main()
{
    stdio_init_all();

    while (!stdio_usb_connected())
    {
        sleep_ms(100);
    }
    sleep_ms(500);

#if PICO_RP2350
    printf(" chip family: RP2350\n");
#else
    printf(" chip family: RP2040\n");
#endif

    size_t bytes = 64 * 1024;
    volatile uint32_t *buf = malloc(bytes);
    if (buf == NULL)
    {
        printf("malloc of %u bytes failed\n", (unsigned)bytes);
    }
    else
    {
        printf("testing %u bytes at %p\n", (unsigned)bytes, (void *)buf);

        uint64_t t0 = time_us_64();
        uint32_t bad = test_pattern(buf, bytes / 4, 0xAAAAAAAA);
        uint64_t dt = time_us_64() - t0;

        printf("pattern 0xAAAAAAAA: %lu bad words, %lu us\n",
               (unsigned long)bad, (unsigned long)dt);
        free((void *)buf);
    }

    while (true)
    {
        printf("I am alive!!!\n");
        sleep_ms(1000);
    }
}