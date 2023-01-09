%define icw1 0x11

%define PIC_1_ctrl 0x20   ; Primary PIC control register
%define PIC_2_ctrl 0xA0   ; Secondary PIC control register 

%define PIC_1_data 0x21   ; Primary PIC data register
%define PIC_2_data 0xA1   ; Secondary PIC data register 

%define IVT_1_BASE 0x20   ; Primary IRQ base address in IVT
%define IVT_2_BASE 0x28   ; Secondary IRQ base address in IVT

Initialize_PIC:
    ;ICW1 initialization
    mov al, icw1
    out PIC_1_ctrl, al    ; primary PIC initialization 
    out PIC_2_ctrl, al    ; secondary PIC initialization


    ;ICW2 initialization
    mov al, IVT_1_BASE      
    out PIC_1_data, al    ; Put base address of first 8 IRQ'S from IVT in the primary PIC controler  

    mov al, IVT_2_BASE    
    out PIC_2_data, al    ; Put base address of second 8 IRQ'S from IVT in the secondary PIC controler 


    ;IWC3 initialization
    mov al, 0x4           ; (0100) IRQ2 bit is set
    out PIC_1_data, al

    mov al, 0x2           ; IRQ2 index
    out PIC_2_data, al

    ;IWC4 initialization
    mov al, 1
    out PIC_1_data, al
    out PIC_2_data, al
    
    
    ; Done
    mov al, 0
    out PIC_1_data, al
    out PIC_2_data, al