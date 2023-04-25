#ifndef FAT_H
#define FAT_H

#include "heap.h"
#include "clock.h"
#include "ata.h"


#define HIDDEN_SECTORS 0x3
#define SECTOR_SIZE 0x200
#define SYSTEM_SECTORS 0xFFFF
#define SECTORS_PER_CLUSTER 1
#define ROOT_ENTRIES 0x200
#define DIR_ENTRY_SIZE sizeof(dir_entry)

#define FAT_SIZE (SYSTEM_SECTORS * 2) 
#define ROOT_SIZE (ROOT_ENTRIES * DIR_ENTRY_SIZE)

#define SECTORS_IN_FAT (FAT_SIZE / SECTOR_SIZE)
#define SECTORS_IN_ROOT (ROOT_SIZE / SECTOR_SIZE)

#define FAT_SECTOR_OFFSET HIDDEN_SECTORS
#define ROOT_SECTOR_OFFSET (FAT_SECTOR_OFFSET + SECTORS_IN_FAT)

#define EOF 0xFFF8
#define BAD_CLUSTER 0xFFF7
#define FAT_SIGNATURE 0xA00A

#define FILE_NAME_SIZE 8
#define EXTENTION_SIZE 3
#define FULL_FILE_NAME_SIZE (FILE_NAME_SIZE + EXTENTION_SIZE + 1)

#define CHECK_FOR_SEPERATOR(c) (c == '/' || c == '\\')


enum FILE_ATTRIBUTES {
	READ_ONLY = 0x1,
	HIDDEN	  = 0x2,
	SYSTEM	  = 0x4,
	VOLUME_ID = 0x8,
	DIRECTORY = 0x10,
	ARCHIVE	  = 0x20
};


struct dir_entry {

	char file_name[FILE_NAME_SIZE];
	char extention[EXTENTION_SIZE];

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

} __attribute__((packed));

typedef struct dir_entry dir_entry;


// Initializes FAT table & root
void initialize_fat();

// Sets up the FAT (assigns initial values)
void fat_setup();

// Creates and sets a dir entry for the file, adds it at the given path and returns it
dir_entry* create_file(char* name, char* path, uint8_t attributes);

// Creates a file (with the function above) and sets its directory flag
dir_entry* create_directory(char* name, char* path, uint8_t attributes);

// Deletes a file (specified in path) - from its directory and from the FAT table
void delete_file(char* path);

// Deletes a directory (specified in path) - from its directory and from the FAT table
// and all of the files and subdirectories inside it
void delete_directory(char* path);

// Updates directory size
void update_dir_size(dir_entry* dir, char* path, bool inc);

// Updates directory size
void update_file_entry(dir_entry* dir, char* path, size_t change, uint16_t new_sector, char* new_name);

// Inserts a file (its dir_entry) into a directory (on disk)
bool insert_file(dir_entry* dir, dir_entry* file);

// Releases all the clusters of a file
void free_file(dir_entry* entry);

// This function edit files - when need to rewrite files content
void edit_file(char* path, char* new_buffer);

//this function move file from one directory to another
void move_file(char* path, char* new_path);

//This function copy a file to a new path
void copy_file(char* path, char* copy_path);

// this function read the file content
void* read_file(char* path);

// Returns the dir_entry of the last specified file/directory in path.
// *If its the root, the dir_entry is zeroed
// if 'containing_dir' isn't null - it will be set to point to the
// containing directory of the wanted file
dir_entry* get_dir_entry(char* path, dir_entry** containing_dir);

// Generates and returns the array of files in the directory that 'dir_path' points to
char** get_files(char* dir_path, uint16_t* count);

// Gets an entry's time field
void get_time(cmos_time* time, uint16_t entry_time);

// Gets an entry's date field
void get_date(cmos_time* time, uint16_t entry_date);

// Prints a file's info
void print_file(dir_entry* file);

// Returns a pointer to the last file name in the given path
char* get_last_file(char* path);

#endif