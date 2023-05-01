#include "keyboard_driver.h"


extern void irq_keyboard();


static bool _shift = false;
static bool _capslock = false;
static bool _read = false;
static bool _edit = false;
static uint16_t _index = 0;
static uint16_t _size = 0;
static char* _string = NULL;

const char keyboard[128] = {

	0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9',
	'0', '-', '=', '\b', '\t', 'q', 'w', 'e', 'r', 't', 'y',
	'u', 'i', 'o', 'p', '[', ']', '\n', 0, 'a', 's', 'd', 'f',
	'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0, '\\', 'z', 'x',
	'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0,  ' ', 0,
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, '-', ' ', 0, ' ',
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
	char ch = keyboard[code];
	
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

		case UP:
			scroll_up();
			break;
		
		case DOWN:
			scroll_down();
			break;
	}

	// in case of released / special key signal
	if (code & RELEASED_BIT || !ch) {
		eoi();
		return;
	}
	if (_read || _edit) {

		// in case more memory is needed for the string
		if (_size > 0 && _size % 0x200 == 0) {
			_string = krealloc(_string, _size + 0x200);
		}

		if (code == DELETE && _index > 0) {
			_index--;
			_size--;
			if (_index == _size) {
				_string[_index] = 0;
				remove_char();
			}
			else {
				memcpy(_string + _index, _string + _index + 1, _size - _index + 1);	// remove char from string
				cursor_step_back();
				clean_rest();
				save_cursor();
				printf("%s", _string + _index);
				save_cursor();
			}
		}
		else if (code == RIGHT && _index < _size) {
			cursor_step_forward();
			_index++;
		}
		else if (code == LEFT && _index > 0) {
			cursor_step_back();
			_index--;
		}
		// in case of a captial letter
		else if ((_capslock || _shift) && ch >= keyboard[KEY_A] && ch <= keyboard[KEY_Z])
			ch = ch - SMALL_CAPITAL_DIF;
		
		// in case of an apostrophe
		else if (_shift && code == APOS)
			ch = '"';
		
		// in case of an > sign
		else if (_shift && code == DOT)
			ch = '>';

		if (code != RIGHT && code != LEFT && code != DELETE && code != ESC) {
			
			if (_index != _size) {

				if (code != ENTER)
					push_text();

				// add the char to the string			
				for (uint16_t i = _size; i > _index; i--)
					_string[i] = _string[i - 1];
			}

			_string[_index] = ch;

			if (code == ENTER && _edit && _index != _size) {
				clean_rest();
				save_cursor();
				printf("%s", _string + _index);
				save_cursor();
			}

			printf("%c", ch);

			_index++;
			_size++;
		}
		else if (code == ESC)
			_string[_size] = ch;
	}
	eoi();
}

// Reads some chars until recieved an enter ('\n')
char* read_string() {
	_index = 0;
	_size = 0;
	_string = kcalloc(1, MAX_PATH_LEN);
	_read = true;
	
	while(_index == 0 || _string[_index - 1] != '\n') {}
	
	memcpy(_string + _index - 1, _string + _index, _size - _index + 1);
	_read = false;
	return _string;
}

// Edits a string, similarly to read_string
char* edit_string(char* str) {

	_index = strlen(str);
	_size = _index;
	_string = str;
	_edit = true;

	printf("%s", str);

	while (_string[_size] != keyboard[ESC]) {}

	_string[_size] = 0;

	// move the cursor to the end of the string
	move_cursor_to_end();

	if (_size > 0)
		for (_size -= 1; _string[_size] == '\n'; _size--) { printf("\n"); }

	_edit= false;
	return _string;
}