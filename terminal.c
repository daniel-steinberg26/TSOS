#include "terminal.h"


static char* _cur_path = NULL;
static uint8_t _index = 0;


// Gets the address of the next parameter in the command
static char* get_next_parameter(char* cmd) {

	while (*cmd && *cmd != SPACE) { cmd++; }

	while (*cmd == SPACE) { cmd++; }

	return cmd;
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