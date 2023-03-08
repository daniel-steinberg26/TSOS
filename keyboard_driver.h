#ifndef KEYBOARD_DRIVER_H
#define KEYBOARD_DRIVER_H

#include "idt.h"


enum KEYBOARD_ENCODER_IO {
	KEYBOARD_ENC_INPUT_BUFF = 0x60,
	KEYBOARD_ENC_CMD_REG	= 0x60
};

enum KEYBOARD_CTRL_IO {
	KEYBOARD_CTRL_STATS_REG = 0x64,
	KEYBOARD_CTRL_CMD_REG	= 0x64
};

enum KEYBOARD_CTRL_STATS_MASK {
	KEYBOARD_CTRL_STATS_MASK_OUT_BUF  = 1,
	KEYBOARD_CTRL_STATS_MASK_IN_BUF	  = 2,
	KEYBOARD_CTRL_STATS_MASK_SYSTEM	  = 4,
	KEYBOARD_CTRL_STATS_MASK_CMD_DATA = 8,
	KEYBOARD_CTRL_STATS_MASK_LOCKED	  = 0X10,
	KEYBOARD_CTRL_STATS_MASK_AUX_BUF  = 0X20,
	KEYBOARD_CTRL_STATS_MASK_TIMEOUT  = 0X40,
	KEYBOARD_CTRL_STATS_MASK_PARITY   = 0X80
};


// Initializes the keyboard
void initialize_keyboard();

// Reads status from keyboard controller
uint8_t keyboard_ctrl_read_status();

// Sends a command to the keyboard controller
void keyboard_ctrl_send_cmd(uint8_t cmd);

// Reads keyboard encoder buffer
uint8_t keyboard_enc_read_buf();

// Sends a command to the keyboard encoder
void keyboard_enc_send_cmd(uint8_t cmd);

#endif