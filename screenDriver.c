#include "screenDriver.h"

static uint8_t _cursor_x = 0;
static uint8_t _cursor_y = 0;
static uint16_t* _cur_pos_addr = (uint16_t*)SCREEN;
static uint16_t* _screen_buffer = NULL;				// the beginning of the whole screen's buffer
static uint16_t* _screen_buffer_beginning = NULL;	// the beginning of the current screen in the buffer
static uint16_t* _cur_buf_pos_addr = NULL;			// the current position of the cursor in the buffer
static uint16_t* _buf_max = NULL;					// the highest address written to
static uint16_t* _hidden_cur_pos = NULL;			// the buffer address of the cursor when it's hidden
static bool _jump_back = false;						// states if the cursor is hidden

// Initializes the screen
void initialize_screen(void* buf) {

	_screen_buffer = buf;
	_cur_buf_pos_addr = _screen_buffer;
	_screen_buffer_beginning = _screen_buffer;
}

// Cleans the screen
void clean_screen() {

	for (uint16_t* i = (uint16_t*)SCREEN; i < (uint16_t*)SCREEN_END; i++) {
		*i = EMPTY;
	}
	move_cursor(0, 0);
}

// Puts the char (c) in 'color' in the current location of the cursor
void put_char(const uint8_t color, unsigned char c) {

	if (c == '\n') {
		move_cursor(0, _cursor_y + 1);
	}
	else if ((uint32_t)_cur_pos_addr != SCREEN_END && c != 0xD) {
		*_cur_pos_addr = (uint16_t)color << 8 | c;
		move_cursor((_cursor_x + 1) % MAX_COLS, _cursor_y + ((_cursor_x + 1) / MAX_COLS));
	}
}

// prints a string with color
void print_string(const uint8_t color, const char* string) {

	for (; *string != 0; string++) {
		put_char(color, *string);
	}
}

// This function moves the cursor on the screen 
void move_cursor(uint32_t x, uint32_t y) {

	// in case of invalid coordinates
	if (x >= MAX_COLS || y >= MAX_ROWS)
		return;

	_cursor_x = x;
	_cursor_y = y;

	uint16_t pos = y * MAX_COLS + x;
	_cur_pos_addr = (uint16_t*)SCREEN + pos;
	outportb(0x3D4, 0xF);
	outportb(0x3D5, (uint8_t)(pos & 0xFF));
	outportb(0x3D4, 0xE);
	outportb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

// Prints a string (and other values) in the current location of the cursor
void printf(const char* str, ...)
{
	va_list args;

	va_start(args, str);

	for (size_t i = 0; i < strlen(str); i++) {

		switch (str[i]) {

			// possibly a parameter / variable to print
		case '%':

			switch (str[i + 1]) {

				// char
			case 'c':
				put_char(WHITE, va_arg(args, int));
				i++;
				break;

				// string
			case 's':
				print_string(WHITE, (const char*)va_arg(args, char*));
				i++;
				break;

				// integer
			case 'd':
			case 'i':
				int dnum = va_arg(args, int);

				// if the number is negativ
				if (dnum < 0) {
					put_char(WHITE, '-');
					dnum *= -1;
				}

				print_string(WHITE, (const char*)itoa(dnum, DEC));
				i++;
				break;

				// unsigned integer
			case 'u':
				print_string(WHITE, (const char*)itoa(va_arg(args, unsigned int), DEC));
				i++;
				break;

				// hex display (unsigned)
			case 'X':
			case 'x':
				print_string(WHITE, "0x");
				print_string(WHITE, (const char*)itoa(va_arg(args, unsigned int), HEX));
				i++;
				break;

				// float
			case 'f':
				double fnum = va_arg(args, double);

				// if the number is negativ
				if (fnum < 0) {
					put_char(WHITE, '-');
					fnum *= -1;
				}

				// print the digits to the left of the decimal point
				print_string(WHITE, (const char*)itoa((int)fnum, DEC));

				put_char(WHITE, '.');

				// print the digits to the right of the decimal point
				print_string(WHITE, (const char*)itoa((int)((fnum - (int)fnum) * FLOAT_DIGITS), DEC));
				i++;
				break;

				// it was just a regular precentage sign
			default:
				put_char(WHITE, str[i]);
			}
			break;

			// regular char
		default:
			put_char(WHITE, str[i]);
		}
	}
	va_end(args);
}

// Removes the last character entered
void remove_char() {

	cursor_step_back();
	*_cur_pos_addr = EMPTY;
}

// Moves the cursor to the former unempty cell
void cursor_step_back() {

	int i = 0;

	// at the first position of the screen do nothing
	if ((uint32_t)_cur_pos_addr == SCREEN) {
		return;
	}
	else {
		// in case the cursor is at the beginning of a line
		if (_cursor_x == 0) {

			move_cursor(MAX_COLS - 1, _cursor_y - 1);	// move to the end of the previous line

			// return to the last char in the line
			for (i = MAX_COLS - 1; *_cur_pos_addr == EMPTY && i >= 0; i--) {
				move_cursor(i, _cursor_y);
			}

			i++;
			if (*_cur_pos_addr != EMPTY)
				move_cursor(++i, _cursor_y);

			else if (i == 0)
				move_cursor(0, _cursor_y);
		}
		else
			move_cursor(_cursor_x - 1, _cursor_y);
	}
}

// Moves the cursor to the next unempty cell
void cursor_step_forward() {

	uint8_t i = 0;

	// at the last position of the screen do nothing
	if ((uint32_t)_cur_pos_addr == SCREEN_END - 2)
		return;

	else {
		// go to the next char in the line
		for (i = _cursor_x + 1; *_cur_pos_addr == EMPTY && i < MAX_COLS; i++)
			move_cursor(i, _cursor_y);

		if (i == MAX_COLS)
			move_cursor(0, _cursor_y + 1);	// move to the start of the next line
		else
			move_cursor(i, _cursor_y);
	}
}

// Advance the charachters from the cursor one cell
void push_text() {

	uint16_t count = 0;

	while (*(_cur_pos_addr + count) != EMPTY && (uint32_t)(_cur_pos_addr + count) != SCREEN_END) { count++; }

	for (; count > 0; count--) {
		*(_cur_pos_addr + count) = *(_cur_pos_addr + count - 1);
	}
}

// Advance the charachters from the cursor one cell
void push_line() {

	uint16_t* pos = NULL;

	// advance all the line till the current one
	for (pos = (uint16_t*)SCREEN_END - MAX_COLS; pos > _cur_pos_addr; pos -= MAX_COLS)
		memcpy(pos + MAX_COLS, pos, MAX_COLS * 2);

	pos += MAX_COLS;

	// clean the next line
	for (uint8_t i = 0; i < MAX_COLS; i++)
		*(pos + i) = EMPTY;

	// copy the current line to the next (from the cursor)
	memcpy(pos, _cur_pos_addr, (size_t)(pos - _cur_pos_addr));

	// clean the advanced text
	for (uint8_t i = 0; i < (uint8_t)(pos - _cur_pos_addr) / 2; i++)
		*(_cur_pos_addr + i) = EMPTY;
}

// Cleans the screen from cursor to end
void clean_rest() {
	for (uint16_t* pos = _cur_pos_addr + 1; pos < (uint16_t*)SCREEN_END; pos++) { *pos = EMPTY; }
}

// Save cursor position
void save_cursor() {

	static uint8_t x = 0;
	static uint8_t y = 0;
	static bool save = true;

	if (save) {
		x = _cursor_x;
		y = _cursor_y;
		save = false;
	}
	else {
		move_cursor(x, y);
		save = true;
	}
}

// Moves the cursor to the row of the end of the printed text
void move_cursor_to_end() {

	uint8_t y = MAX_ROWS - 1;

	for (uint16_t* pos = (uint16_t*)SCREEN_END - MAX_COLS; *pos == EMPTY; pos -= MAX_COLS) { y--; }

	move_cursor(0, y);
}