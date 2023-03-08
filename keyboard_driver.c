#include "keyboard_driver.h"


extern void irq_keyboard();


// Initializes the keyboard
void initialize_keyboard() {
	
	// set intterupt 33, the one that is called when IRQ1 is triggered, to be keyboard handler
	i86_install_ir(33, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT,
		0x08, (uint32_t)irq_keyboard);
}

// Reads status from keyboard controller
uint8_t keyboard_ctrl_read_status() {
	return inportb(KEYBOARD_CTRL_STATS_REG);
}

// Sends a command to the keyboard controller
void keyboard_ctrl_send_cmd(uint8_t cmd) {
	
	// wait for keyboard controller input buffer to be clear
	while (true) {
		if (!(keyboard_ctrl_read_status() & KEYBOARD_CTRL_STATS_MASK_IN_BUF))
			break;
	}
	outportb(KEYBOARD_CTRL_CMD_REG, cmd);
}

// Reads keyboard encoder buffer
uint8_t keyboard_enc_read_buf() {
	return inportb(KEYBOARD_ENC_INPUT_BUFF);
}

// Sends a command to the keyboard encoder
void keyboard_enc_send_cmd(uint8_t cmd) {

	// wait for keyboard controller input buffer to be clear
	while (true) {
		if (!(keyboard_ctrl_read_status() & KEYBOARD_CTRL_STATS_MASK_IN_BUF))
			break;
	}
	outportb(KEYBOARD_ENC_CMD_REG, cmd);
}