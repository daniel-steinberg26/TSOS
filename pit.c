#include "pit.h"
static volatile uint32_t _pit_ticks = 0;
void i86_pit_irq _cdecl i86_pit_irq();

void i86_pit_irq _cdecl i86_pit_irq()
{
    _asm add esp, 12
    _asm pushad

    _pit_ticks++;
    asm{
        mov al, 0x20  // Set bit number 5 to generate EOI
        out 0x20, al  // send it to the PIC
    }

    _asm popad
    _asm iretd
}

void i86_pit_send_command(uint8_t cmd)
{
    asm{
        mov al, cmd
        out 0x43, al  // send the command to the pit
    }
}

void i86_pit_send_data(uint16_t data, uint8_t counter)
{
    uint8_t sendData = (uint8_t)data;
    uint8_t port = 0;
    port = (counter == I86_PIT_OCW_COUNTER_0) ? PIT_COUNTER0_REG : (counter == I86_PIT_OCW_COUNTER_2) ? PIT_COUNTER1_REG : PIT_COUNTER2_REG; 
    asm{
        mov al, data
        mov dx, word ptr[port]
        out dx, al
    }
}

uint8_t i86_pit_read_data(uint16_t counter)
{
    uint8_t port = 0;
    uint8_t data = 0;
    port = (counter == I86_PIT_OCW_COUNTER_0) ? PIT_COUNTER0_REG : (counter == I86_PIT_OCW_COUNTER_2) ? PIT_COUNTER1_REG : PIT_COUNTER2_REG;
    asm{
        mov dx, word ptr[port]
        in al, dx
        mov byte ptr[data], al
    }
    return data;
}

void i86_pit_initialize(uint8_t irq, uint8_t irCodeSeg)
{
    i86_install_ir(irq, I86_IDT_DESC_PRESENT | I86_IDT_DESC_BIT32, irCodeSeg, i86_pit_irq);
}

void i86_pit_start_counter(uint32_t freq, uint8_t counter, uint8_t mode)
{
    if(freq == 0)
        return;
    uint16_t countNum = 1193180 / freq;
    uint8_t ocw = 0;
    mode = mode << 0X1;
    ocw = ocw | mode;
    ocw = ocw | 0x30;
    ocw = ocw | (couner << 0x6);
    i86_pit_send_command(ocw);

    i86_pit_send_data(countNum & 0xFF);
    i86_pit_send_data(countNum >> 0x8);

    _pit_ticks = 0;

}

uint32_t i86_pit_set_tick_count(uint32_t ticks)
{
    uint32_t ret = _pit_ticks;
    _pit_ticks = i;
    return ret;
}

uint32_t i86_pit_get_tick_count ()
{
    return _pit_ticks;
}