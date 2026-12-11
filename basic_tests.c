#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/multicore.h"

#define TX_PIN 14
#define RX_PIN 15
#define BIT_US 104

static void send_byte(uint8_t b)
{
    gpio_put(TX_PIN, 0);
    busy_wait_us_32(BIT_US);
    for (int i = 0; i < 8; i++) {
        gpio_put(TX_PIN, (b >> i) & 1);
        busy_wait_us_32(BIT_US);
    }
    gpio_put(TX_PIN, 1);
    busy_wait_us_32(BIT_US);
}

static void rx_core(void)
{
    while (true) {
        while (gpio_get(RX_PIN));
        busy_wait_us_32(BIT_US * 3 / 2);
        uint8_t b = 0;
        for (int i = 0; i < 8; i++) {
            b |= gpio_get(RX_PIN) << i;
            busy_wait_us_32(BIT_US);
        }
        multicore_fifo_push_blocking(b);
    }
}

int main()
{
    stdio_init_all();
    while (!stdio_usb_connected()) sleep_ms(100);
    sleep_ms(5000);

    gpio_init(TX_PIN);
    gpio_set_dir(TX_PIN, GPIO_OUT);
    gpio_put(TX_PIN, 1);

    gpio_init(RX_PIN);
    gpio_set_dir(RX_PIN, GPIO_IN);
    gpio_pull_up(RX_PIN);

    multicore_launch_core1(rx_core);
    sleep_ms(100);

    const char *msg = "Hello from GP14\n";
    while (true) {
        for (const char *p = msg; *p; p++) {
            send_byte(*p);
            printf("%c", (char)multicore_fifo_pop_blocking());
        }
        sleep_ms(2000);
    }
}