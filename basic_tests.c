#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"

#define PWDN_PIN 11
#define RST_PIN  12
#define SDA_PIN  4
#define SCL_PIN  5

int main()
{
    stdio_init_all();
    while (!stdio_usb_connected()) sleep_ms(100);
    sleep_ms(500);

    gpio_init(PWDN_PIN);
    gpio_set_dir(PWDN_PIN, GPIO_OUT);
    gpio_put(PWDN_PIN, 0);

    gpio_init(RST_PIN);
    gpio_set_dir(RST_PIN, GPIO_OUT);
    gpio_put(RST_PIN, 0);
    sleep_ms(10);
    gpio_put(RST_PIN, 1);
    sleep_ms(100);

    i2c_init(i2c0, 50 * 1000);
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN);
    gpio_pull_up(SCL_PIN);

    printf("SDA idles at %d, SCL idles at %d\n", gpio_get(SDA_PIN), gpio_get(SCL_PIN));

    while (true) {
        int found = 0;
        for (int addr = 0x08; addr < 0x78; addr++) {
            uint8_t reg = 0x0A, val;
            if (i2c_write_blocking(i2c0, addr, &reg, 1, false) >= 0) {
                printf("something answered at 0x%02X\n", addr);
                found++;
            }
        }
        if (!found) printf("nothing answered\n");
        sleep_ms(2000);
    }
}