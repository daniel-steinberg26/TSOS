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

/* Read data from address on hard disk to the buffer
   sector_index - LBA of starting sector
   sectors - number of sectors to read from
   buffer - address to read to
*/
void ata_read(uint32_t sector_index, size_t sectors, void* buffer) {

    cli();

    wait_busy();

    // send number of sectors to read
    outportb(PORT_SECTORS_NUM, sectors);

    // send starting sector to read
    outportb(PORT_LOW_LBA, (uint8_t)sector_index);
    outportb(PORT_MID_LBA, (uint8_t)(sector_index >> 8));
    outportb(PORT_HIGH_LBA, (uint8_t)(sector_index >> 16));

    // choose drive and head
    outportb(PORT_DRIVE_HEAD, DRIVE);

    outportb(PORT_COMMAND, ATA_READ);

    // wait until buffer is ready
    wait_busy();
    wait_drq();

    // read to buffer
    for (uint16_t i = 0; i < sectors * (SECTOR_SIZE / 2); i++) {

        if (!(i % (SECTOR_SIZE / 2))) {
            wait_busy();
            wait_drq();
        }

        ((uint16_t*)buffer)[i] = inportw(PORT_DATA_PRIMARY);

        io_delay();
    }

    sti();
}

/* Write data from buffer to the address on hard disk
   sector_index - LBA of starting sector
   sectors - number of sectors to write to
   buffer - address to read from
*/
void ata_write(uint32_t sector_index, size_t sectors, void* buffer) {

    cli();

    wait_busy();

    // send number of sectors to read
    outportb(PORT_SECTORS_NUM, sectors);

    // send starting sector to read
    outportb(PORT_LOW_LBA, (uint8_t)sector_index);
    outportb(PORT_MID_LBA, (uint8_t)(sector_index >> 8));
    outportb(PORT_HIGH_LBA, (uint8_t)(sector_index >> 16));

    // choose drive and head
    outportb(PORT_DRIVE_HEAD, DRIVE);

    outportb(PORT_COMMAND, ATA_WRITE);

    // wait until buffer is ready
    wait_busy();
    wait_drq();

    // write to disk
    for (uint16_t i = 0; i < sectors * (SECTOR_SIZE / 2); i++) {

        if (!(i % (SECTOR_SIZE / 2))) {
            wait_busy();
            wait_drq();
        }

        outportw(PORT_DATA_PRIMARY, ((uint16_t*)buffer)[i]);

        io_delay();
    }

    sti();
}