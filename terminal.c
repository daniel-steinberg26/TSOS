#include "terminal.h"


static char* _cur_path = NULL;
static uint8_t _index = 0;


// Gets the address of the next parameter in the command
static char* get_next_parameter(char* cmd) {

	while (*cmd && *cmd != SPACE) { cmd++; }

	while (*cmd == SPACE) { cmd++; }

	return cmd;
}

// Counts how many parameters the command recieved
static uint8_t count_parameters(char* cmd) {
	
	uint8_t count = 0;

	for (char* par = get_next_parameter(cmd); *par; count++, par = get_next_parameter(par)) {}

	return count;
}

/* Conects the addition path to the current one in a new var and returns a pointer to it.
 * ".." represents the former directory.
 * Input: the path addition.
 * Output: composed path (current '+' addition).
 */
static char* generate_path(char* path) {

	char* reg_path = kcalloc(1, MAX_PATH_LEN);
	char* temp = NULL;
	uint8_t i = _index;
	strcat(reg_path, _cur_path);

	while (*path) {

		if (strcmptil(path, "..", '/')) {
			if (i != ROOT_LEN) {
				temp = get_last_file(reg_path);
				*(temp - 1) = 0;
				i = (uint8_t)(temp - reg_path - 1);
			}
			path += *(path + 2) ? 3 : 2;
		}
		else {
			strcat(reg_path, "/");
			temp = strcattil(reg_path, path, '/');
			i += (uint8_t)(temp - path + 1);		// increase index accordingly
			path = temp + (*temp ? 1 : 0);			// advance path
		}
	}
	if (i == ROOT_LEN)
		reg_path[i + 1] = 0;

	return reg_path;
}

/* Navigates to a directory according to the parameter recieved.
 * If succeeded it changes the current path, else it prints an error message.
 * Input: the command recieved.
 * Output: none.
 */
static void cd(char* cmd) {

	uint8_t par_num = count_parameters(cmd);
	
	if (par_num > 1)
		printf("Error: too many arguments entered\n");
	
	// no arguments - return to root
	else if (par_num == 0) {
		_index = ROOT_LEN;
		_cur_path[_index] = 0;
	}
	else {
		// add the parameter to the current path
		char* par = get_next_parameter(cmd);
		char* path = generate_path(par);
		dir_entry* entry = get_dir_entry(path + ROOT_LEN + 1, NULL);	// search the new path
		
		// if doesn't exist
		if (!entry)
			printf("Error: %s: No such file or directory\n", path);
		else {
			// if the path leads to a file
			if (entry->file_name[0] && !(entry->attributes & DIRECTORY))
				printf("Error: %s: Not a directory\n", path);
			else {
				_index = strlen(path) + 1;
				par = _cur_path;
				_cur_path = path;
				path = par;
			}
			free(entry);
		}
		free(path);
		_cur_path[_index] = 0;	// delimit new path or separate it from the added parameter
	}
}

// Executes a command
static void execute_command(char* cmd) {

	if (strcmptil(cmd, CD, SPACE)) {
		cd(cmd);
	}
	else if (strcmptil(cmd, LS, SPACE)) {
		ls(cmd);
	}
	else {
		char* save = get_next_parameter(cmd);
		if (*save)
			*(save - 1) = 0;
		printf("%s: command not found\n", cmd);
		if (*save)
			*(save - 1) = SPACE;
	}

}

// Initializes the CMD
void initialize_terminal() {

	char* cmd = NULL;
	_cur_path = kcalloc(1, MAX_PATH_LEN);
	strcat(_cur_path, ROOT);
	_index = ROOT_LEN;
	
	while (true) {

		printf("%s>", _cur_path);
		cmd = read_string();
		execute_command(cmd);
		free(cmd);
	}
}