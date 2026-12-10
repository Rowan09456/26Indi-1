#include "pico/stdio.h"
#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include "hog_gamepad.h"
#include "gamepad_layout.h"

/*
    I normally would not explain what a main file is, but it is worth noting
    that main is essentially being used as a middleman between gamepad_layout 
    (which is responsible for data structure and GPIO configuration/operations)
    and hog_gamepad (which is responsible for Bluetooth gamepad services/operations)

    main is used to initialize these modules and, when needed, exchange data between
    modules
*/
void push_input_report();

int main()
{
    cyw43_init(&cyw43_state);
    if (cyw43_arch_init()) {
        printf("cyw43 init failed\n");
        return -1;
    }

    stdio_init_all();
    sleep_ms(10000);

    printf("Initializing Bluetooth connection\n");

    sleep_ms(2000);

    gamepad_hog_init();
    gamepad_init();

    while (true) {
        //printf("Hello, world!\n");
        cyw43_arch_poll();
        tight_loop_contents();

        //push_input_report();
        //send_report(one_input());
        send_report(probe_input());
        sleep_ms(1000);
    }
    return 0;
}

void push_input_report(){
    send_report(grab_gamepad_data());
}