#include "terminal.h"


static char* _cur_path = NULL;
static uint8_t _index = 0;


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