#include <stdio.h>
#include "pico/stdlib.h"

int main()
{
    stdio_init_all();

    while (!stdio_usb_connected())
    {
        sleep_ms(1000);
    }

    sleep_ms(5000);

    #if PICO_RP2350
        printf("RP2350 chip family\n");
    #else
        printf("Not RP2350 chip family\n");
    #endif

    while (true) {
        printf("I am alive!!!\n");
        sleep_ms(1000);
    }
}
