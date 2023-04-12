#ifndef ATA_H
#define ATA_H

#include "hal.h"

#define ATA_READ  0x20
#define ATA_WRITE 0x30

#define SECTOR_SIZE 0x200

#define BUSY 0x80
#define DRQ  0x40

#define DRIVE 0x40

enum ATA_PORTS {

	PORT_DATA_PRIMARY = 0x1F0,
	PORT_FEATURES	  = 0x1F1,
	PORT_SECTORS_NUM  = 0x1F2,
	PORT_LOW_LBA	  = 0x1F3,
	PORT_MID_LBA	  = 0x1F4,
	PORT_HIGH_LBA	  = 0x1F5,
	PORT_DRIVE_HEAD	  = 0x1F6,
	PORT_COMMAND	  = 0x1F7,

	PORT_ALT_STATUS_PRIMARRY = 0x3F6
};


/* Read data from address on hard disk to the buffer
   sector_index - LBA of sector
   sectors - number of sectors to read
   buffer - address to read to
*/
void ata_read(uint32_t sector_index, size_t sectors, void* buffer);

/* Write data from buffer to the address on hard disk
   sector_index - LBA of starting sector
   sectors - number of sectors to write to
   buffer - address to read from
*/
void ata_write(uint32_t sector_index, size_t sectors, void* buffer);

#endif