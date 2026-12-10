#ifndef GAMEPAD_LAYOUT_H
#define GAMEPAD_LAYOUT_H

void gamepad_init(void);
uint8_t* grab_gamepad_data();
uint8_t* probe_input();
uint8_t* reset_input();
uint8_t* one_input();
#endif