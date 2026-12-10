#include <stdint.h>
#include <string.h>
#include "pico/stdlib.h"
#include "pico/rand.h"
#include "gamepad_layout.h"

/*
    Gamepad_layout.c

    this module...
        * Establishes GPIO pins for controller input (not yet implemented)
        * Structures input data for the purposes of predictability and readability
        * Structures controller data and sends to hog_gamepad for Bluetooth transmission
*/

struct joystick{
    uint8_t ammnt_x;
    uint8_t ammnt_y;
};

// Gamepad triggers 
struct trigger{
    uint8_t ammnt;
};

// Accounts for all binary GPIO inputs
struct button{
    uint8_t buttonState;
};

struct gamepad{
    struct joystick joysticks[4];
    struct trigger triggers[2];
    struct button buttons[8];
};

struct gamepad p1;

void gamepad_init(){
    struct joystick js_array[4] = {{0,0}, {0,0}};
    struct trigger t_array[2] = {{0}, {0}};
    struct button b_array[8] = {{0}, {0}, {0}, {0}, 
                                {0}, {0}, {0}, {0}};
    memcpy(p1.joysticks, js_array, sizeof(js_array));
    memcpy(p1.triggers, t_array, sizeof(t_array));
    memcpy(p1.buttons, b_array, sizeof(b_array));
}

// returns current gamepad state
uint8_t* grab_gamepad_data(){
    //  Convert button inputs into one binary string

    /*
        Structure will be treated as follows:
        [Sq, Tri, Circ, X, Select, Pause, RB, LB]
    */
    uint8_t buttons = 0b0;
    for (int i = 0; i < sizeof(p1.buttons); i++){
        if(p1.buttons[i].buttonState == 0b0){buttons = buttons * 0b10;}
        else{
            buttons += 0b1;
            buttons = buttons * 0b10;    
        }
    }

    // Return inputs in format consistent with HID descriptor
    buttons = buttons/0b10;
    static uint8_t allInputs[7];
    allInputs[0] = buttons;
    allInputs[1] = p1.joysticks[0].ammnt_x;
    allInputs[2] = p1.joysticks[0].ammnt_y;
    allInputs[3] = p1.joysticks[1].ammnt_x;
    allInputs[4] = p1.joysticks[1].ammnt_y;
    allInputs[5] = p1.triggers[0].ammnt;
    allInputs[6] = p1.triggers[1].ammnt;
    return allInputs;
}

/*
    Testing functions.
*/
uint8_t* probe_input(){
    static uint8_t allInputs[7];
    allInputs[0] = (uint8_t)get_rand_32() & 0xFF;
    allInputs[1] = (uint8_t)((int32_t)(get_rand_32() % 255) - 125);
    allInputs[2] = (uint8_t)((int32_t)(get_rand_32() % 255) - 125);
    allInputs[3] = (uint8_t)((int32_t)(get_rand_32() % 255) - 125);
    allInputs[4] = (uint8_t)((int32_t)(get_rand_32() % 255) - 125);
    allInputs[5] = (uint8_t)get_rand_32() & 0xFF;
    allInputs[6] = (uint8_t)get_rand_32() & 0xFF;
    return allInputs;
}


uint8_t* one_input(){
    static uint8_t allInputs[7];
    allInputs[0] = 0b10000000;
    allInputs[1] = 0;
    allInputs[2] = 0;
    allInputs[3] = 0;
    allInputs[4] = 0;
    allInputs[5] = 0;
    allInputs[6] = 0;
    return allInputs;
}

uint8_t* reset_input(){
    static uint8_t allInputs[7];
    allInputs[0] = 0;
    allInputs[1] = 0;
    allInputs[2] = 0;
    allInputs[3] = 0;
    allInputs[4] = 0;
    allInputs[5] = 0;
    allInputs[6] = 0;
    return allInputs;
}