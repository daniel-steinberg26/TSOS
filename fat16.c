#include "fat16.h"


void* _fat = NULL;
void* _root = NULL;

uint16_t _root_entries = 0;


// Writes the fat on the RAM to the fat on the disk
static void fat_write(void* buffer) {
	ata_write(FAT_SECTOR_OFFSET, SECTORS_IN_FAT, buffer);
}

// Writes a sector of the fat on the RAM to the fat on the disk
static void fat_update(void* buffer, uint16_t cluster) {

	uint16_t index = cluster / (SECTOR_SIZE / sizeof(uint16_t));
	ata_write(FAT_SECTOR_OFFSET + index, 1, buffer + index * SECTOR_SIZE);
}

// Reads the fat on the disk to the fat on the RAM
static void fat_read(void* buffer) {
	ata_read(FAT_SECTOR_OFFSET, SECTORS_IN_FAT, buffer);
}

// Writes the root on the RAM to the root on the disk
//static void root_write(void* buffer) {
//	ata_write(ROOT_SECTOR_OFFSET, SECTORS_IN_ROOT, buffer);
//}

// Writes a sector of the root on the RAM to the root on the disk
static void root_update(void* buffer, uint16_t entry_index) {

	uint16_t index = entry_index / (SECTOR_SIZE / DIR_ENTRY_SIZE);
	ata_write(ROOT_SECTOR_OFFSET + index, 1, buffer + index * SECTOR_SIZE);
}

// Reads the root on the disk to the root on the RAM
static void root_read(void* buffer) {
	ata_read(ROOT_SECTOR_OFFSET, SECTORS_IN_ROOT, buffer);
}

// Cleans a cluster
static void clean_cluster(uint16_t cluster) {

	void* buffer = kcalloc(1, SECTOR_SIZE);
	ata_write(cluster, 1, buffer);
	free(buffer);
}

// Sets an entry's name & extention
static void set_name(char* name, dir_entry* entry) {

	uint8_t i = 0;

	for (i = 0; *name && *name != '.' && i < FILE_NAME_SIZE; i++, name++)
		entry->file_name[i] = *name;

	if (*name) {
		name++;
		for (i = 0; *name && i < EXTENTION_SIZE; i++, name++)
			entry->extention[i] = *name;
	}
}

// Sets an entry's time related fields
static void set_time(cmos_time time, dir_entry* entry) {

	uint16_t entry_time = time.seconds / 2;
	entry_time |= ((uint16_t)time.minutes << 5);
	entry_time |= ((uint16_t)time.hour << 11);

	entry->creation_time = entry_time;
	entry->last_modification_time = entry_time;

	entry_time = time.day;
	entry_time |= ((uint16_t)time.month << 5);
	entry_time |= (((uint16_t)time.year - 1980) << 9);

	entry->creation_date = entry_time;
	entry->last_access_date = entry_time;
	entry->last_modification_date = entry_time;
}

// Gets an entry's time field
void get_time(cmos_time* time, uint16_t entry_time) {

	time->seconds = (uint8_t)((entry_time & 0x1F) * 2);
	time->minutes = (uint8_t)((entry_time & 0x7E0) >> 5);
	time->hour = (uint8_t)((entry_time & 0xF800) >> 11);
}

// Gets an entry's date field
void get_date(cmos_time* time, uint16_t entry_date) {

	time->day = (uint8_t)(entry_date & 0x1F);
	time->month = (uint8_t)((entry_date & 0x1E0) >> 5);
	time->year = ((entry_date & 0xFE00) >> 9) + 1980;
}

// Generates a file name from a dir entry
static char* generate_full_name(dir_entry* entry) {

	char* name = kcalloc(1, FULL_FILE_NAME_SIZE + 1);
	char* ret_name = name;
	char* entry_name = entry->file_name;

	uint8_t j = 0;

	for (j = 0; j < FILE_NAME_SIZE + EXTENTION_SIZE; j++) {

		// if the char isn't null add to name
		if (entry_name[j]) {
			*name = entry_name[j];
			name++;
		}
		// add '.' at the end of the name if there is an extention
		if (j == FILE_NAME_SIZE - 1 && entry_name[FILE_NAME_SIZE]) {
			*name = '.';
			name++;
		}
	}
	*name = 0;		// end string with NULL terminator

	return ret_name;
}
// Returns if file_name is the same as the entry's name
static bool compare_names(char* file_name, dir_entry* entry) {

	char* name = generate_full_name(entry);
	char* save_name = name;

	bool ret = false;

	// compare names
	while (*file_name && !CHECK_FOR_SEPERATOR(*file_name) && *file_name == *name) { file_name++; name++; }

	ret = (!(*file_name) || CHECK_FOR_SEPERATOR(*file_name)) && !(*name);

	free(save_name);

	return ret;
}

// Returns the index of a the first free cluster (marked 0 in the FAT table)
static uint16_t fat_find_free_cluster() {

	for (uint16_t i = HIDDEN_SECTORS; i < SYSTEM_SECTORS; i++) {
		if (((uint16_t*)_fat)[i] == 0)
			return i;
	}
	return 0;
}

// Returns a pointer to the last file name in the given path
char* get_last_file(char* path) {

	char* file = NULL;
	while (*path) {
		file = path;
		while (*path && !CHECK_FOR_SEPERATOR(*path)) { path++; }
		if (*path)
			path++;
	}
	return file;
}

// Initializes FAT table & root
void initialize_fat() {

	_fat = (void*)(vmmngr_map_page(NULL, FAT_SIZE / BLOCK_SIZE, 0));
	_root = (void*)(vmmngr_map_page(NULL, ROOT_SIZE / BLOCK_SIZE, 0));

	// load the fat and the root from the disk
	fat_read(_fat);
	root_read(_root);

	// in case there is no fat on the disk (first run)
	if (((uint16_t*)_fat)[0] != FAT_SIGNATURE) {
		memset(_fat, 0, FAT_SIZE);
		memset(_root, 0, ROOT_SIZE);
		fat_setup();
		return;
	}
	else {
		// count root entries
		for (uint16_t i = 0; i < ROOT_ENTRIES; i++) {
			if ((((dir_entry*)_root) + i)->file_name[0])
				_root_entries++;
		}
	}
}

// Sets up the FAT (assigns initial values)
void fat_setup() {

	// set boot sector sectors
	for (uint16_t i = 0; i < FAT_SECTOR_OFFSET; i++) {
		((uint16_t*)_fat)[i] = FAT_SIGNATURE;
	}

	// set FAT & root sectors
	for (uint16_t i = FAT_SECTOR_OFFSET; i < ROOT_SECTOR_OFFSET + SECTORS_IN_ROOT; i++) {
		((uint16_t*)_fat)[i] = i + 1;
	}
	((uint16_t*)_fat)[FAT_SECTOR_OFFSET + SECTORS_IN_FAT - 1] = EOF;
	((uint16_t*)_fat)[ROOT_SECTOR_OFFSET + SECTORS_IN_ROOT - 1] = EOF;

	// write to disk
	fat_write(_fat);
}

// Creates and sets a dir entry for the file, adds it at the given path and returns it
dir_entry* create_file(char* name, char* path, uint8_t attributes) {

	cmos_time time = read_rtc();
	dir_entry* file_entry = NULL;
	dir_entry* containing_directory = NULL;
	dir_entry* directory_entry = NULL;

	directory_entry = get_dir_entry(path, &containing_directory);	// get the wanted directory to store the file

	// check for error
	if (!directory_entry || (directory_entry->file_name[0] && !(directory_entry->attributes & DIRECTORY))) {
		printf("Error: path doesn't exist\n");
		file_entry = NULL;
	}
	// check for file with the same name
	else {
		// create the new path
		char* new_path = kcalloc(1, strlen(path) + 1 + strlen(name) + 1);
		strcat(new_path, path);
		if (*path)
			strcat(new_path, "/");
		strcat(new_path, name);
		
		// find if there is already a file with this name
		file_entry = get_dir_entry(new_path, NULL);

		if (file_entry) {
			printf("Error: there is already a file named: \"%s\" in this directory\n", name);
			free(file_entry);
			file_entry = NULL;
		}
		else
			file_entry = kcalloc(1, DIR_ENTRY_SIZE);

		free(new_path);
	}

	if (file_entry) {

		// set the entry's fields
		set_name(name, file_entry);
		file_entry->attributes = attributes;
		set_time(time, file_entry);
		file_entry->first_cluster = fat_find_free_cluster();

		// in case of zero free disk space
		if (!file_entry->first_cluster) {
			printf("Error: not enough disk space\n");
			free(file_entry);
			file_entry = NULL;
		}
		else {
			// mark cluster as used
			((uint16_t*)_fat)[file_entry->first_cluster] = EOF;
			fat_update(_fat, file_entry->first_cluster);
			clean_cluster(file_entry->first_cluster);

			// check for root
			if (!directory_entry->file_name[0])
				directory_entry->first_cluster = ROOT_SECTOR_OFFSET;

			// in case insert failed
			if (!insert_file(directory_entry, file_entry)) {

				if (!directory_entry->file_name[0])
					printf("Error: root is full\n");
				else
					printf("Error: not enough disk space\n");

				free(file_entry);
				file_entry = NULL;
			}
			// in case the path doesn't belong to the root
			else if (directory_entry->file_name[0])
				update_dir_size(containing_directory, path, true);
			else
				_root_entries++;	// update root entries number
		}
		free(directory_entry);
	}
	free(containing_directory);

	return file_entry;
}

// Creates a file (with the function above) and sets its directory flag
dir_entry* create_directory(char* name, char* path, uint8_t attributes) {
	return create_file(name, path, attributes | DIRECTORY);
}

// Deletes a file (specified in path) - from its directory and from the FAT table
void delete_file(char* path) {

	dir_entry* directory_entry = NULL;
	dir_entry* containing_directory = NULL;
	void* buffer = NULL;
	char* name = NULL;
	uint16_t sector = 0;
	uint16_t i = 0;

	// extract the file's name from the path
	name = get_last_file(path);

	if (name != path)
		*(name - 1) = 0;	// "remove" last file in path

	else {
		i = path[0];		// make path seems empty
		path[0] = 0;
	}

	directory_entry = get_dir_entry(path, &containing_directory);	// get the file's containing directory

	if (name == path)
		path[0] = (char)i;

	// check for error
	if (!directory_entry)
		printf("Error: path doesn't exist\n");

	// check for root
	else if (directory_entry->file_name[0] == 0) {
		
		// for each dir_entry check if its name is the wanted one
		for (i = 0; i < ROOT_ENTRIES; i++) {

			if (compare_names(name, ((dir_entry*)_root) + i)) {
				free_file(((dir_entry*)_root) + i);
				memset(((dir_entry*)_root) + i, 0, DIR_ENTRY_SIZE);		// remove the wanted dir_entry from its directory
				root_update(_root, i);									// update root on disk
				break;
			}
		}

		// in case the file isn't in the root
		if (i == ROOT_ENTRIES)
			printf("Error: path doesn't exist\n");
		else
			_root_entries--;	// update root entries number
	}
	else {

		buffer = kcalloc(1, SECTOR_SIZE);
		sector = directory_entry->first_cluster;

		while (sector != EOF) {

			// Read directory entries
			ata_read(sector, 1, buffer);

			// for each dir_entry check if its name is the wanted one
			for (i = 0; i < SECTOR_SIZE / DIR_ENTRY_SIZE; i++) {

				if (compare_names(name, ((dir_entry*)buffer) + i)) {
					free_file(((dir_entry*)buffer) + i);
					memset(((dir_entry*)buffer) + i, 0, DIR_ENTRY_SIZE);	// remove the wanted dir_entry from its directory
					ata_write(sector, 1, buffer);							// update disk
					break;
				}
			}

			// in case the file isn't in this sector
			if (i == SECTOR_SIZE / DIR_ENTRY_SIZE)
				sector = ((uint16_t*)_fat)[sector];		// go to the next cluster of the directory

			else {
				update_dir_size(containing_directory, path, false);
				break;
			}
		}

		free(buffer);

		if (sector == EOF)
			printf("Error: path doesn't exist\n");
	}

	if (name != path)
		*(name - 1) = '/';				// "restore" last file in path

	free(directory_entry);
	free(containing_directory);
}

// Deletes a directory (specified in path) - from its directory and from the FAT table
// and all of the files and subdirectories inside it
void delete_directory(char* path) {

	dir_entry* entry = NULL;
	dir_entry* directory_entry = get_dir_entry(path, NULL);
	uint32_t path_len = strlen(path);
	void* buffer = NULL;
	char* name = kcalloc(1, path_len + 1 + FULL_FILE_NAME_SIZE + 1);
	char* entry_name = NULL;
	uint16_t sector = 0;
	uint16_t i = 0;

	// check for error
	if (!directory_entry)
		printf("Error: path doesn't exist\n");

	// check for root
	else if (directory_entry->file_name[0] == 0)
		printf("Error: the root can not be deleted\n");

	// check for file instead of a directory
	else if (!(directory_entry->attributes & DIRECTORY))
		printf("Error: the path represents a file\n");

	else {

		buffer = kcalloc(1, SECTOR_SIZE);
		sector = directory_entry->first_cluster;

		while (sector != EOF) {

			// Read directory entries
			ata_read(sector, 1, buffer);

			// for each dir_entry check if its name is the wanted one
			for (i = 0; i < SECTOR_SIZE / DIR_ENTRY_SIZE; i++) {

				entry = (((dir_entry*)buffer) + i);

				if (entry->attributes & DIRECTORY) {
					memcpy(name, path, path_len + 1);			// copy path to name
					entry_name = generate_full_name(entry);		// get the entry's name
					name[path_len] = '/';						// add seperator
					name[path_len + 1] = 0;						// add null terminator
					strcat(name, entry_name);					// add entry's name to the path (name)
					delete_directory(name);
					free(entry_name);
				}
				else if (entry->file_name[0])
					free_file(entry);
			}

			sector = ((uint16_t*)_fat)[sector];		// go to the next cluster of the directory
		}

		free(buffer);
		delete_file(path);		// delete the directory itself
	}

	free(name);
	free(directory_entry);
}

void update_dir_size(dir_entry* dir, char* path, bool inc) {
	update_file_entry(dir, path, (inc ? DIR_ENTRY_SIZE : -DIR_ENTRY_SIZE), 0, NULL);
}

// Inserts a file (its dir_entry) into a directory (on disk)
bool insert_file(dir_entry* dir, dir_entry* file) {

	void* buffer = kcalloc(1, SECTOR_SIZE);
	uint16_t sector = dir->first_cluster;
	uint16_t former_sector = 0;
	uint8_t i = 0;
	bool success = true;

	while (sector != EOF) {

		// Read directory entries
		ata_read(sector, 1, buffer);

		for (i = 0; i < SECTOR_SIZE / DIR_ENTRY_SIZE; i++) {
			if (!(((dir_entry*)buffer)[i].file_name[0]))        // in case the dir entry is empty
				break;
		}

		if (i < SECTOR_SIZE / DIR_ENTRY_SIZE) {
			memcpy((dir_entry*)buffer + i, file, DIR_ENTRY_SIZE);    // add file to dir on the buffer
			ata_write(sector, 1, buffer);                            // write the edited buffer to the disk
			if (dir->first_cluster == ROOT_SECTOR_OFFSET)
				memcpy(_root + (sector - ROOT_SECTOR_OFFSET) * SECTOR_SIZE, buffer, SECTOR_SIZE);    // update RAM root
			break;
		}

		former_sector = sector;
		sector = ((uint16_t*)_fat)[former_sector];        // go to the next cluster of the directory
	}

	// in case there isn't enough space in the directory
	if (sector == EOF && dir->first_cluster != ROOT_SECTOR_OFFSET) {
		sector = fat_find_free_cluster();
		if (sector == 0)
			success = false;
		else {
			((uint16_t*)_fat)[former_sector] = sector;
			((uint16_t*)_fat)[sector] = EOF;
			clean_cluster(sector);
		}
	}
	// in case the root is full
	else if (sector == EOF && dir->first_cluster == ROOT_SECTOR_OFFSET)
		success = false;

	free(buffer);
	return success;
}

//Releases all the clusters of a file
void free_file(dir_entry* entry) {

	uint16_t cluster = entry->first_cluster;
	uint16_t next_cluster = 0;

	while (cluster != EOF) {
		next_cluster = ((uint16_t*)_fat)[cluster];	// get next cluster
		((uint16_t*)_fat)[cluster] = 0;				// mark cluster as free
		cluster = next_cluster;
	}
}

// Returns the dir_entry of the last specified file/directory in path.
// *If its the root, the dir_entry is zeroed
// if 'containing_dir' isn't null - it will be set to point to the
// containing directory of the wanted file
dir_entry* get_dir_entry(char* path, dir_entry** containing_dir) {

	char* dir = path;

	void* buffer = kcalloc(1, SECTOR_SIZE);

	dir_entry* entry = kcalloc(1, DIR_ENTRY_SIZE);
	dir_entry* ret_entry = kcalloc(1, DIR_ENTRY_SIZE);

	if (containing_dir)
		*containing_dir = kcalloc(1, DIR_ENTRY_SIZE);

	uint16_t sector = ROOT_SECTOR_OFFSET;
	uint8_t i = 0;

	while (*dir) {

		// in case end of file was reached - meaning the path doesn't exist
		if (sector == EOF) {
			free(ret_entry);
			ret_entry = NULL;
			break;
		}
		
		// Read directory entries
		ata_read(sector, 1, buffer);

		// for each dir_entry check if its name is the wanted one
		for (i = 0; i < SECTOR_SIZE / DIR_ENTRY_SIZE; i++) {

			if (compare_names(dir, ((dir_entry*)buffer) + i)) {
				memcpy(entry, ((dir_entry*)buffer) + i, DIR_ENTRY_SIZE);
				break;
			}
		}

		// in case the file isn't in this sector
		if (i == SECTOR_SIZE / DIR_ENTRY_SIZE)
			sector = ((uint16_t*)_fat)[sector];		// go to the next cluster of the directory

		else {
			// promote dir to the next file in the path
			while (*dir && !CHECK_FOR_SEPERATOR(*dir)) { dir++; }

			if (CHECK_FOR_SEPERATOR(*dir))
				dir++;

			// in case the file is a directory
			if (entry->attributes & DIRECTORY) {
				// in case the containing dir is wanted and the end of the path was reached
				if (!(*dir) && containing_dir)
					memcpy(*containing_dir, ret_entry, DIR_ENTRY_SIZE);

				memcpy(ret_entry, entry, DIR_ENTRY_SIZE);	// keep it as the last specified directory
				sector = entry->first_cluster;				// search in this directory
			}
			// in case its a file
			else {
				// in case the file isn't the last specifeid on the path - error 
				if (*dir)
					sector = EOF;
				else {
					// in case the containing dir is wanted
					if (containing_dir)
						memcpy(*containing_dir, ret_entry, DIR_ENTRY_SIZE);
					memcpy(ret_entry, entry, DIR_ENTRY_SIZE);
				}
				break;
			}

		}
	}

	// free allocated memory
	free(buffer);
	free(entry);

	return ret_entry;
}

// Prints a file's info
void print_file(dir_entry* file) {
	cmos_time time;
	get_date(&time, file->creation_date);
	get_time(&time, file->creation_time);
	printf("name: %s  |  ext: %s  |  date: %s  |  time: %s\n", file->file_name, file->extention, dtoa(time), ttoa(time));
}

// Sorts the list of names in alphabetical order
static void sort_files(char** files, uint16_t count) {

	char* file = NULL;
	for (uint16_t i = 0; i < count - 1; i++) {
		for (uint16_t j = 0; j < count - i - 1; j++) {
			if (strcmp(files[j], files[j + 1]) == 1) {
				file = files[j + 1];
				files[j + 1] = files[j];
				files[j] = file;
			}
		}
	}
}

// Generates and returns the array of files in the directory that 'dir_path' points to
char** get_files(char* dir_path, uint16_t* count)
{
	dir_entry* directory = get_dir_entry(dir_path, NULL);
	char** files = NULL;
	char* file_name = NULL;
	void* buffer = NULL;
	uint16_t sector = 0;
	uint16_t i = 0;
	uint16_t offset = 0;

	if (!directory)
		return NULL;

	if (directory->file_name[0] && !(directory->attributes & DIRECTORY)) {
		*count = 1;
		free(directory);
		return NULL;
	}
	sector = directory->file_name[0] ? directory->first_cluster : ROOT_SECTOR_OFFSET;

	*count = directory->file_name[0] ? directory->size / DIR_ENTRY_SIZE : _root_entries;	// get files' num

	if (*count == 0) {
		*count = 2;
		return NULL;
	}

	files = kcalloc(*count, sizeof(char*));
	buffer = directory->file_name[0] ? kmalloc(SECTOR_SIZE) : _root - SECTOR_SIZE;

	do {
		if (directory->file_name[0])
			ata_read(sector, 1, buffer);
		else
			buffer += SECTOR_SIZE;

		for (i = 0, offset = 0; offset < SECTOR_SIZE / DIR_ENTRY_SIZE; offset++) {

			// if the dir_entry exists
			if ((((dir_entry*)buffer) + offset)->file_name[0]) {

				// generate a full file name from it and add it to the array
				file_name = generate_full_name(((dir_entry*)buffer) + offset);
				files[i] = file_name;
				i++;
				if (*count == i)
					break;
			}
		}
		sector = ((uint16_t*)_fat)[sector];

	} while (sector != EOF && i < *count);

	if (directory->file_name[0])
		free(buffer);

	sort_files(files, *count);	// sort the list

	return files;
}

void update_file_entry(dir_entry* dir, char* path, size_t change, uint16_t new_sector, char* new_name) {
	void* buffer = path;
	char* name = NULL;
	uint16_t sector = dir->first_cluster;
	uint16_t i = 0;

	// extract the dir's name from the path
	name = get_last_file(path);

	buffer = kcalloc(1, SECTOR_SIZE);

	if (!dir->file_name[0])
		sector = ROOT_SECTOR_OFFSET;

	while (sector != EOF) {

		// Read directory entries
		ata_read(sector, 1, buffer);

		// for each dir_entry check if its name is the wanted one
		for (i = 0; i < SECTOR_SIZE / DIR_ENTRY_SIZE; i++) {

			if (compare_names(name, ((dir_entry*)buffer) + i)) {
				if (change) // if the size isn't zero we want to change the size of the dir entry
					(((dir_entry*)buffer) + i)->size += change;	// decrease or increase size
				if (new_name) // if the new name paramter isn't null, we want to change the name in the dir entry
					memcpy((((dir_entry*)buffer) + i)->file_name, name, strlen(new_name));
				if (new_sector) {
					// clears the first sector and then change the first_cluster feild in the entry
					((uint16_t*)_fat)[(((dir_entry*)buffer) + i)->first_cluster] = 0;
					fat_update(_fat, (((dir_entry*)buffer) + i)->first_cluster);
					(((dir_entry*)buffer) + i)->first_cluster = new_sector; // changes the first sector
				}
				ata_write(sector, 1, buffer);											// update disk
				if (!dir->file_name[0])
					memcpy(_root + SECTOR_SIZE * (sector - ROOT_SECTOR_OFFSET) + DIR_ENTRY_SIZE * i, ((dir_entry*)buffer) + i, DIR_ENTRY_SIZE);
				break;
			}
		}

		// in case the file isn't in this sector
		if (i == SECTOR_SIZE / DIR_ENTRY_SIZE)
			sector = ((uint16_t*)_fat)[sector];		// go to the next cluster of the directory
		else
			break;
	}
	free(buffer);
}

/*
this function returns the last cluster of the file
parameter: the first cluster of the file
return: the last cluster of the file
*/
static uint16_t find_last_cluster(uint16_t first_cluster)
{
	uint16_t next_cluster = ((uint16_t*)_fat)[first_cluster];
	if (next_cluster == EOF)
		return first_cluster;
	while (((uint16_t*)_fat)[next_cluster] != EOF)
	{
		next_cluster = ((uint16_t*)_fat)[next_cluster];
	}
	return next_cluster;
}

/*
this is a recursive function that free number of clusters from the end of a file cluster list
parameters: cluster: the current cluster, clusters_to_free: the number of custers we need to free,
i: number of clusters we already freed
return: none
*/
static void free_clusters(uint16_t cluster, uint16_t clusters_to_free, uint16_t* i)
{
	if (((uint16_t*)_fat)[cluster] == EOF) { // if we reached the end if a file we need to start clearing the clusters
		*i++; // i++ is used to count the number of clusters we already freed
		((uint16_t*)_fat)[cluster] = 0;
		fat_update(_fat, cluster);
		return;
	}
	else if (*i == 0) {
		free_clusters(((uint16_t*)_fat)[cluster], clusters_to_free, i);
	}
	if (*i >= 1 && *i < clusters_to_free) { // this if checks if we still need to free clusters and free it when needed
		((uint16_t*)_fat)[cluster] = 0;
		fat_update(_fat, cluster);
		*i++;
	}
	else if (*i == clusters_to_free) { // put EOF in the last new cluster
		((uint16_t*)_fat)[cluster] = EOF;
		fat_update(_fat, cluster);
	}
}

/*
This function edit files - when need to rewrite files content
parametrs:  are the path of the file and the new content
return: none
*/
void edit_file(char* path, char* new_buffer) {
	dir_entry* containing_dir = NULL;
	dir_entry* file_dir_entry = NULL;
	uint16_t free_cluster = 0;
	uint16_t curr_cluster = 0;

	file_dir_entry = get_dir_entry(path, &containing_dir);
	if (!file_dir_entry) { return; }

	uint16_t new_buffer_size = strlen(new_buffer) / SECTOR_SIZE + (strlen(new_buffer) % SECTOR_SIZE ? 1 : 0);
	uint16_t old_buffer_size = file_dir_entry->size / SECTOR_SIZE + (file_dir_entry->size % SECTOR_SIZE ? 1 : 0);

	update_file_entry(containing_dir, path, strlen(new_buffer) - file_dir_entry->size, 0, NULL);

	// finds the last cluster in order to rearrange the amount of clusters if needed
	if (new_buffer_size - old_buffer_size > 0) { // if new buffer is bigger, we need to add clusters
		uint16_t last_cluster = find_last_cluster(file_dir_entry->first_cluster);
		while (new_buffer_size - 1 > old_buffer_size) {
			// first find free cluster and put EOF in it
			free_cluster = fat_find_free_cluster();
			((uint16_t*)_fat)[free_cluster] = EOF;
			fat_update(_fat, free_cluster);

			((uint16_t*)_fat)[last_cluster] = free_cluster; // add the new cluster and update it on the fat
			fat_update(_fat, last_cluster);

			last_cluster = free_cluster; // the last cluster now is the one we just find, and the size of the buffer increased
			old_buffer_size++;
		}
	}
	else if (new_buffer_size - old_buffer_size < 0) { // if new buffer is smaller, we need to free clusters
		uint16_t i = 0;
		free_clusters(file_dir_entry->first_cluster, old_buffer_size - new_buffer_size - 1, &i);
	}

	// rewrite all the clusters including the new one's if needed
	curr_cluster = file_dir_entry->first_cluster;
	for (int i = 0; i < new_buffer_size; i++, new_buffer += SECTOR_SIZE) {
		ata_write(curr_cluster, 1, new_buffer);
		curr_cluster = ((uint16_t*)_fat)[curr_cluster];
	}
}

/*
this function reamoves dir entries which means deleting a file without realising his clusters on the memory.
parameters: the path of the file that needs to be removed
return: this function returns a copy of the deleted dir entry
*/
static dir_entry* remove_entry(char* path) {
	
	dir_entry* directory_entry = NULL;
	dir_entry* containing_directory = NULL;
	dir_entry* file_dir_entry = get_dir_entry(path, NULL);
	void* buffer = NULL;
	char* name = NULL;
	uint16_t sector = 0;
	uint16_t i = 0;

	// extract the file's name from the path
	name = get_last_file(path);
	
	if (name != path)
		*(name - 1) = 0;				// "remove last file in path
	
	else {
		i = path[0];
		path[0] = 0;
	}

	directory_entry = get_dir_entry(path, &containing_directory);	// get the file's containing directory
	
	if (name == path)
		path[0] = (char)i;

	// check for error
	if (!directory_entry)
		printf("Error: path doesn't exist\n");

	// check for root
	else if (directory_entry->file_name[0] == 0) {

		// for each dir_entry check if its name is the wanted one
		for (i = 0; i < ROOT_ENTRIES; i++) {

			if (compare_names(name, ((dir_entry*)_root) + i)) {
				memset(((dir_entry*)_root) + i, 0, DIR_ENTRY_SIZE);		// remove the wanted dir_entry from its directory
				root_update(_root, i);									// update root on disk
				break;
			}
		}

		// in case the file isn't in the root
		if (i == ROOT_ENTRIES)
			printf("Error: path doesn't exist\n");
		else
			_root_entries--;	// update root entries number

	}
	else {

		buffer = kcalloc(1, SECTOR_SIZE);
		sector = directory_entry->first_cluster;

		while (sector != EOF) {

			// Read directory entries
			ata_read(sector, 1, buffer);

			// for each dir_entry check if its name is the wanted one
			for (i = 0; i < SECTOR_SIZE / DIR_ENTRY_SIZE; i++) {

				if (compare_names(name, ((dir_entry*)buffer) + i)) {
					memset(((dir_entry*)buffer) + i, 0, DIR_ENTRY_SIZE);	// remove the wanted dir_entry from its directory
					ata_write(sector, 1, buffer);							// update disk
					break;
				}
			}

			// in case the file isn't in this sector
			if (i == SECTOR_SIZE / DIR_ENTRY_SIZE)
				sector = ((uint16_t*)_fat)[sector];		// go to the next cluster of the directory
			
			else {
				update_dir_size(containing_directory, path, false);
				break;
			}
		}

		free(buffer);

		if (sector == EOF)
			printf("Error: path doesn't exist\n");
	}

	if (name != path)
		*(name - 1) = '/';				// "restore last file in path
	
	free(directory_entry);
	free(containing_directory);

	return file_dir_entry;
}

/*
This function move file from one directory to another
parameters: the current path of the file, and the new path we want to move to
return: none
*/
void move_file(char* path, char* new_path) {
	dir_entry* old_dir_entry = NULL;
	dir_entry* new_dir_entry = NULL;
	dir_entry* entry = NULL;
	dir_entry* directory = NULL;
	char* name = NULL;
	char* full_path = NULL;

	// remove file dir entry in order to create new one in new path 
	old_dir_entry = remove_entry(path);
	if (!old_dir_entry) { return; }

	full_path = kcalloc(1, strlen(new_path) + FULL_FILE_NAME_SIZE + 2);
	strcat(full_path, new_path);
	strcat(full_path, "/");

	// create new file entry with the old info
	name = generate_full_name(old_dir_entry);
	new_dir_entry = create_file(name, new_path, old_dir_entry->attributes);
	if (!new_dir_entry) { free(full_path); free(old_dir_entry); free(name); return; }
	strcat(full_path, name);

	// update the size and the first cluster in the new dir entry to the values in the old dir entry
	entry = get_dir_entry(full_path, &directory);
	if (!entry) { free(full_path); free(old_dir_entry); free(new_dir_entry); free(name); return; }
	update_file_entry(directory, full_path, old_dir_entry->size, old_dir_entry->first_cluster, NULL);

	free(full_path);
	free(name);
	free(entry);
	free(directory);
	free(old_dir_entry);
	free(new_dir_entry);
}

/*
This function copy a file to a new path
parameters: the path of the current path and the new path we want to copy to
return: none
*/
void copy_file(char* path, char* copy_path) {
	dir_entry* containing_dir = NULL;
	dir_entry* dst_containing_dir = NULL;
	dir_entry* file_dir_entry = get_dir_entry(path, &containing_dir);
	dir_entry* copy_dir_entry = 0;
	void* buffer = NULL;
	char* full_path = NULL;
	char* file_name = NULL;

	full_path = kcalloc(1, strlen(copy_path) + FULL_FILE_NAME_SIZE + 2);

	// build the full path
	file_name = generate_full_name(file_dir_entry);
	strcat(full_path, copy_path);
	strcat(full_path, "/");
	strcat(full_path, file_name);

	if (!strcmp(path, full_path)) {
		printf("ERROR! the given paths are the same\n");
		free(full_path);
		free(file_name);
		free(file_dir_entry);
		return;
	}

	// create new file with the same information on the other dir entry
	copy_dir_entry = create_file(file_name, copy_path, file_dir_entry->attributes);
	if (!copy_dir_entry) { free(full_path); free(file_name); free(file_dir_entry); return; }

	uint16_t file_sector = file_dir_entry->first_cluster;
	uint16_t copy_sector = copy_dir_entry->first_cluster;
	uint16_t prev_copy_sector = 0;
	buffer = kcalloc(1, SECTOR_SIZE);
	do {
		// read the first sector of the original file and write it to the new sector of the copy
		ata_read(file_sector, 1, buffer);
		ata_write(copy_sector, 1, buffer);
		// move to the next cluster and add new cluters to the copy file
		file_sector = ((uint16_t*)_fat)[file_sector];
		prev_copy_sector = copy_sector;
		copy_sector = fat_find_free_cluster();
		((uint16_t*)_fat)[prev_copy_sector] = copy_sector;
		fat_update(_fat, prev_copy_sector);
	} while (file_sector != EOF); // while the end of file isn't reached, keep reading the next cluster

	// get the directory dir entry of the file in order to update the size of the file
	dst_containing_dir = get_dir_entry(copy_path, NULL);
	update_file_entry(dst_containing_dir, full_path, file_dir_entry->size, 0, NULL);

	// put EOF in the last sector
	((uint16_t*)_fat)[prev_copy_sector] = EOF;
	fat_update(_fat, prev_copy_sector);

	free(buffer);
	free(dst_containing_dir);
	free(full_path);
	free(file_name);
	free(file_dir_entry);
	free(copy_dir_entry);
	free(containing_dir);
}

// this function read the file content
void* read_file(char* path)
{
	void* buffer = 0;
	dir_entry* entry = get_dir_entry(path, NULL);
	if (!entry) {
		printf("Error: %s: No such file or directory\n", path);
		return NULL;
	}
	if (!entry->size)
		return NULL;

	if (entry->size % SECTOR_SIZE)
		buffer = kcalloc(entry->size / SECTOR_SIZE + 1, SECTOR_SIZE);
	else
		buffer = kcalloc(entry->size / SECTOR_SIZE, SECTOR_SIZE);

	uint16_t sector = entry->first_cluster;
	for (uint16_t i = 0; sector != EOF; i += SECTOR_SIZE) {
		ata_read(sector, 1, buffer + i);
		sector = ((uint16_t*)_fat)[sector];
	}
	return buffer;
}