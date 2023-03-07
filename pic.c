#include "pic.h"

void initialize_pic() {

    //ICW1 initialization
    outportb(PIC_1_CTRL, ICW1);        // primary PIC initialization 
    outportb(PIC_2_CTRL, ICW1);        // secondary PIC initialization

    //ICW2 initialization
    outportb(PIC_1_DATA, IVT_1_BASE);  // Put base address of first 8 IRQ'S from IVT in the primary PIC controler  
    outportb(PIC_2_DATA, IVT_2_BASE);  // Put base address of second 8 IRQ'S from IVT in the secondary PIC controler 

    //IWC3 initialization
    outportb(PIC_1_DATA, 0x04);        // (0100) IRQ2 bit is set
    outportb(PIC_2_DATA, 0x02);        // IRQ2 index

    //IWC4 initialization
    outportb(PIC_1_DATA, 0x01);
    outportb(PIC_2_DATA, 0x01);

    // Done
    outportb(PIC_1_DATA, 0x00);
    outportb(PIC_2_DATA, 0x00);
}