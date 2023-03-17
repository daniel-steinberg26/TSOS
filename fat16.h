#ifndef FAT_H
#define FAT_H

#include "heap.h"


#define FILE_NAME_SIZE 8
#define EXTENSION_SIZE 3


enum FILE_ATTRIBUTES {
	READ_ONLY = 0x1,
	HIDDEN	  = 0x2,
	SYSTEM	  = 0x4,
	VOLUME_ID = 0x8,
	DIRECTORY = 0x10,
	ARCHIVE	  = 0x20
};


typedef struct dir_entry {

	char file_name[FILE_NAME_SIZE];
	char extention[EXTENSION_SIZE];

	uint8_t attributes;

	uint8_t reserved1;

	uint8_t creation;

	uint16_t creation_time;
	uint16_t creation_date;

	uint16_t last_access_date;

	uint16_t reserved2;

	uint16_t last_modification_time;
	uint16_t last_modification_date;

	uint16_t first_cluster;

	size_t size;

} __attribute__((packed)) dir_entry;

#endif