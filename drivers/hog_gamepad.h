#ifndef GAMEPAD_HID_H
#define GAMEPAD_HID_H

void gamepad_hog_init(void);
void send_report(uint8_t* report);
#endif