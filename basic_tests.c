#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"

#define PWDN_PIN 11
#define RST_PIN  12
#define SDA_PIN  4
#define SCL_PIN  5
#define CAM_ADDR 0x30

static void write_reg(uint8_t reg, uint8_t val)
{
    uint8_t buf[2] = {reg, val};
    i2c_write_blocking(i2c0, CAM_ADDR, buf, 2, false);
}

static int read_reg(uint8_t reg)
{
    uint8_t val;
    if (i2c_write_blocking(i2c0, CAM_ADDR, &reg, 1, false) < 0) return -1;
    if (i2c_read_blocking(i2c0, CAM_ADDR, &val, 1, false) < 0) return -1;
    return val;
}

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
    sleep_ms(50);

    i2c_init(i2c0, 100 * 1000);
    gpio_set_function(SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SDA_PIN);
    gpio_pull_up(SCL_PIN);

    write_reg(0xFF, 0x01);

    while (true) {
        int pid = read_reg(0x0A);
        int ver = read_reg(0x0B);
        if (pid < 0 || ver < 0)
            printf("no answer from camera\n");
        else
            printf("PID 0x%02X VER 0x%02X\n", pid, ver);
        sleep_ms(1000);
    }
}