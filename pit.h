#define TERMINAL_COUNT 0
#define ONE_SHOT 0X2
#define RATE_GENERATOR 0X4
#define SQUARE_WAVE_GEN 0x6
#define SOFTWARE_TRIGGERED 0X8
#define HARDWARE_TRIGGERED 0xA
#define PIT_COUNTER0_REG 0X40
#define PIT_COUNTER1_REG 0X41
#define PIT_COUNTER2_REG 0x42
#define PIT_COMMAND_REG 0X43

#define I86_PIT_OCW_COUNTER_0 0		//00000000
#define I86_PIT_OCW_COUNTER_1 0x40	//01000000
#define I86_PIT_OCW_COUNTER_2 0x80	//10000000


void i86_pit_send_command(uint8_t cmd);
void i86_pit_send_data(uint16_t data, uint8_t counter);
uint8_t i86_pit_read_data(uint8_t counter);
void i86_pit_initialize(uint8_t irq, uint8_t irCodeSeg);
void i86_pit_start_counter(uint32_t freq, uint8_t counter, uint8_t mode);
uint32_t i86_pit_set_tick_count(uint32_t ticks);
uint32_t i86_pit_get_tick_count ();