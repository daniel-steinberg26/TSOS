#include "ata.h"

static void wait_busy() {
    while (inportb(PORT_COMMAND) & BUSY) {}
}

static void wait_drq() {
    while (!(inportb(PORT_COMMAND) & DRQ)) {}
}

static void io_delay() {

    inportb(PORT_ALT_STATUS_PRIMARRY);
    inportb(PORT_ALT_STATUS_PRIMARRY);
    inportb(PORT_ALT_STATUS_PRIMARRY);
    inportb(PORT_ALT_STATUS_PRIMARRY);
}
