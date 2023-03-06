#ifndef CLOCK_H
#define CLOCK_H

#include "hal.h"
#include "idt.h"


#define BCD_TO_BINARY(bcd) ((bcd / 16 * 10) + (bcd & 0xF))
#define HERTZ(ms) (1024 * (ms / 1000.0))

#define HOUR_FORMAT_24_FLAG 0x02
#define BINARY_MODE_FLAG 0x04
#define PM_FLAG 0x80

#define DATE_STR_LEN 11
#define TIME_STR_LEN 9

#define ISRAEL_OFFSET 2
#define CURRENT_MILLENNIA 2000


enum CMOS_PORTS {

	CMOS_REGISTERS = 0x70,
	CMOS_RW		   = 0x71
};

enum CMOS_REGISTERS_OFFSETS {
	//  content       offset		   range
		SECONDS		 = 0X00,		// 0-59
		MINUTES		 = 0X02,		// 0-59
		hour		 = 0X04,		// 0-23 / 1-12
		WEEK_DAY	 = 0X06,		// 1(Sunday)-7
		DAY_OF_MONTH = 0X07,		// 1-31
		MONTH		 = 0X08,		// 1-12
		YEAR		 = 0X09,		// 0-99
		CENTURY		 = 0X32,		// 19-20
		STATUS_REG_A = 0X0A,
		STATUS_REG_B = 0X0B,
		NMI_REG_B	 = 0X8B,
		REG_C		 = 0x0C
};

typedef struct cmos_time_registers {
	uint8_t seconds;
	uint8_t minutes;
	uint8_t hour;
	uint8_t day;
	uint8_t month;
	uint32_t year;
} cmos_time;

// Get the value of a rtc register (the input is its offset)
uint8_t get_rtc_register(enum CMOS_REGISTERS_OFFSETS reg);

// Set the value of a rtc register (the input is its offset)
void set_rtc_register(enum CMOS_REGISTERS_OFFSETS reg, uint8_t value);

// Check if the cmos is currently updating
bool get_update_in_progress_flag();

// Initialize the clock
void initialize_clock();

// The clock's handler
void rtc_handler();

// Get the values of the rtc's time registers
cmos_time rtc_get_time();

// Gets the current time
cmos_time read_rtc();

// Converts cmos_time to string in format dd:mm:yyyy
char* dtoa(cmos_time date);

// Converts cmos_time to string in format hh:mm:ss
char* ttoa(cmos_time time);

// First call starts the timer the second returns how much time has passed
uint32_t timer();

// Waits 'time' miliseconds
void wait(uint32_t ms);

#endif