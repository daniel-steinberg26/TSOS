#include "terminal.h"


static char* _cur_path = NULL;
static uint8_t _index = 0;


// Gets the address of the next parameter in the command
static char* get_next_parameter(char* cmd) {

	while (*cmd && *cmd != SPACE) { cmd++; }

	while (*cmd == SPACE) { cmd++; }

	return cmd;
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