#include "keyboard_driver.h"


extern void irq_keyboard();


static bool _shift = false;
static bool _capslock = false;
static bool _read = false;
static uint16_t _index = 0;
static char* _string = NULL;

const char keyboard[128] = {

	0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9',
	'0', '-', '=', '\b', '\t', 'q', 'w', 'e', 'r', 't', 'y',
	'u', 'i', 'o', 'p', '[', ']', '\n', 0, 'a', 's', 'd', 'f',
	'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\', 'z', 'x',
	'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0,  ' ', 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '-', 0, 0, 0,
	'+', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};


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

// Handles a signal from the keyboard
void keyboard_handler() {
	
	while (!(keyboard_ctrl_read_status() & KEYBOARD_CTRL_STATS_MASK_OUT_BUF)) {}

	int code = keyboard_enc_read_buf();
	
	// in case of a special key
	switch (code)
	{
		// shift pressed
		case LSHIFT:
		case RSHIFT:
			_shift = true;
			break;

		// shift released
		case LSHIFT + RELEASED_BIT:
		case RSHIFT + RELEASED_BIT:
			_shift = false;
			break;

		// capslock pressed
		case CAPSLOCK:
			_capslock = !_capslock;
			break;
	}

	// in case of released / special key signal
	if (code & RELEASED_BIT || !keyboard[code]) {
		eoi();
		return;
	}

	if (_read) {

		// in case more memory is needed for the string
		if (_index > 0 && _index % 0x200 == 0) {
			_string = krealloc(_string, _index + 0x200);
		}

		if (code == DELETE && _index > 0) {
			_index--;
			_string[_index] = 0;
			remove_char();
		}
		// in case of a captial letter
		else if (code != ESC && (_capslock || _shift) && keyboard[code] >= keyboard[KEY_A] && keyboard[code] <= keyboard[KEY_Z])
			_string[_index] = keyboard[code] - SMALL_CAPITAL_DIF;

		else
			_string[_index] = keyboard[code];

		if (code != DELETE && code != ESC) {
			printf("%c", _string[_index]);
			_index++;
		}
	}
	eoi();
}

// Reads some chars until recieved an enter ('\n')
char* read_string() {
	_index = 0;
	_string = kcalloc(1, MAX_PATH_LEN);
	_read = true;
	
	while(_index == 0 || _string[_index - 1] != '\n') {}
	
	_string[_index - 1] = 0;
	_read = false;
	return _string;
}

// Edits a string, similarly to read_string
char* edit_string(char* str) {

	printf("%s", str);

	_index = strlen(str);
	_string = str;
	_read = true;
	
	while (_string[_index] != keyboard[ESC]) {}
	
	_string[_index] = 0;
	_read = false;
	return _string;
}