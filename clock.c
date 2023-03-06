#include "clock.h"

static uint32_t _time_counter = 0;

extern void irq_rtc();

// Get the value of a rtc register (the input is its offset)
uint8_t get_rtc_register(enum CMOS_REGISTERS_OFFSETS reg) {
	outportb(CMOS_REGISTERS, reg);
	return inportb(CMOS_RW);
}

// Set the value of a rtc register (the input is its offset)
void set_rtc_register(enum CMOS_REGISTERS_OFFSETS reg, uint8_t value) {
	outportb(CMOS_REGISTERS, reg);
	outportb(CMOS_RW, value);
}

// Check if the cmos is currently updating
bool get_update_in_progress_flag() {
	outportb(CMOS_REGISTERS, STATUS_REG_A);
	return (bool)(inportb(CMOS_RW) & 0x80);
}

// Initialize the clock
void initialize_clock() {

	// set intterupt 40, the one that is called when IRQ8 is triggered, to be rtc_handler
	i86_install_ir(40, I86_IDT_DESC_BIT_32 | I86_IDT_DESC_PRESENT,
		0x08, (uint32_t)irq_rtc);

	// turning on IRQ8
	cli();
	uint8_t reg_b = get_rtc_register(NMI_REG_B);
	set_rtc_register(NMI_REG_B, reg_b | 0x40);
	sti();
}

// The clock's handler
void rtc_handler() {

	_time_counter++;

	get_rtc_register(REG_C);	// to make sure the next IRQ8 will happen

	eoi();
}

// Get the values of the rtc's time registers
cmos_time rtc_get_time()
{
	cmos_time time;

	time.seconds = get_rtc_register(SECONDS);
	time.minutes = get_rtc_register(MINUTES);
	time.hour = (get_rtc_register(hour) + ISRAEL_OFFSET) % 0x24;
	time.day = get_rtc_register(DAY_OF_MONTH);
	time.month = get_rtc_register(MONTH);
	time.year = get_rtc_register(YEAR);

	return time;
}

// Gets the current time
cmos_time read_rtc() {

	cmos_time rtc1;
	cmos_time rtc2;

	do {
		while (get_update_in_progress_flag());		// waits till a possible update ends

		rtc1 = rtc_get_time();

		while (get_update_in_progress_flag());

		rtc2 = rtc_get_time();

	} while (rtc2.seconds != rtc1.seconds || rtc2.minutes != rtc1.minutes || rtc2.hour != rtc1.hour
		|| rtc2.day != rtc1.day || rtc2.month != rtc1.month || rtc2.year != rtc1.year);

	uint8_t b_reg = get_rtc_register(STATUS_REG_B);

	// in case the values are in bcd mode
	if (!(b_reg & BINARY_MODE_FLAG)) {
		rtc1.seconds = BCD_TO_BINARY(rtc1.seconds);
		rtc1.minutes = BCD_TO_BINARY(rtc1.minutes);
		rtc1.hour = (uint8_t)BCD_TO_BINARY((rtc1.hour & ~PM_FLAG)) | (uint8_t)(rtc1.hour & PM_FLAG);
		rtc1.day = BCD_TO_BINARY(rtc1.day);
		rtc1.month = BCD_TO_BINARY(rtc1.month);
		rtc1.year = BCD_TO_BINARY(rtc1.year);
	}
	// in case of 12 hour format
	if (!(b_reg & HOUR_FORMAT_24_FLAG)) {
		if (rtc1.hour & PM_FLAG)
			rtc1.hour = ((rtc1.hour & ~PM_FLAG) + 12) % 24;
		else
			rtc1.hour &= ~PM_FLAG;
	}

	rtc1.year += CURRENT_MILLENNIA;
	return rtc1;
}

// Converts cmos_time to string in format dd:mm:yyyy
char* dtoa(cmos_time date)
{
	static char date_str[DATE_STR_LEN];

	memset(date_str, 0, DATE_STR_LEN);
	strcat(date_str, itoa(date.day, DEC));
	strcat(date_str, "/");
	strcat(date_str, itoa(date.month, DEC));
	strcat(date_str, "/");
	strcat(date_str, itoa(date.year, DEC));

	return date_str;
}

// Converts cmos_time to string in format hh:mm:ss
char* ttoa(cmos_time time) {

	static char time_str[TIME_STR_LEN];

	memset(time_str, 0, TIME_STR_LEN);
	strcat(time_str, itoa(time.hour, DEC));
	strcat(time_str, ":");
	strcat(time_str, itoa(time.minutes, DEC));
	strcat(time_str, ":");
	strcat(time_str, itoa(time.seconds, DEC));

	return time_str;
}

// First call starts the timer the second returns how much time has passed
uint32_t timer() {

	static bool active = false;
	static uint32_t counter = 0;

	if (active) {
		active = false;
		return _time_counter - counter;
	}

	counter = _time_counter;
	active = true;
	return 0;
}

// Waits 'time' miliseconds
void wait(uint32_t ms) {

	printf("start\n");
	printf("%d\n", _time_counter);
	int t = 0;
	if (!ms)
		return;

	uint32_t cur = _time_counter;
	while (cur + HERTZ(ms) > _time_counter) {
		if (t < 6) {
			t++;
			printf("%d\n", _time_counter);
		}
	}

	printf("end\n");
	printf("%d\n", _time_counter);
}