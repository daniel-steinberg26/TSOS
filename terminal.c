#include "terminal.h"


static char* _cur_path = NULL;
static uint8_t _index = 0;


// Gets the address of the next parameter in the command
static char* get_next_parameter(char* cmd) {
	bool text = false;
	while (*cmd && (*cmd != SPACE || text)) { if (*cmd == '\"') { text = !text; } cmd++; }

	while (*cmd == SPACE) { cmd++; }

	return cmd;
}

// Counts how many parameters the command recieved
static uint8_t count_parameters(char* cmd) {
	
	uint8_t count = 0;

	for (char* par = get_next_parameter(cmd); *par; count++, par = get_next_parameter(par)) {}

	return count;
}

// Generate an array of pointers to the parameters recieved, it seperates them with nulls
static char** get_parameters(char* cmd, uint8_t* par_num) {
	
	bool text = false;

	*par_num = count_parameters(cmd);
	if (!*par_num)
		return NULL;

	char** pars = kcalloc(*par_num, sizeof(char*));		// allocate memory for array of pointers
	
	cmd = get_next_parameter(cmd);

	for( uint8_t i = 0; *cmd && i < *par_num; i++) {

		pars[i] = cmd;
		
		while (*cmd && (*cmd != SPACE || text)) { if (*cmd == '\"') {text = !text; } cmd++; }

		while (*cmd == SPACE) { *cmd = 0; cmd++; }		// replace ' ' seperators with nulls
	}

	return pars;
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

	if (_index == ROOT_LEN)
		_cur_path[ROOT_LEN + 1] = 0;
}

/* Prints the files' names of a directory according to the parameter recieved.
 * Input: the command recieved.
 * Output: none.
 */
static void ls(char* cmd) {

	char* path = NULL;
	char** pars = NULL;
	char** files = NULL;
	uint16_t count = 0;
	uint8_t par_num = 0;

	pars = get_parameters(cmd, &par_num);

	if (_index == ROOT_LEN)
		*(_cur_path + ROOT_LEN + 1) = 0;

	if (par_num == 0) {
		pars = kcalloc(1, sizeof(char*));
		pars[0] = _cur_path + _index;
		par_num = 1;
	}

	for (uint8_t i = 0; i < par_num; i++) {

		count = 0;

		path = generate_path(pars[i]);
		files = get_files(path + ROOT_LEN + 1, &count);

		if (!files) {
			if (count == 2 && par_num > 1)
				printf("%s:\n\n", pars[i]);
			else if (count == 1)
				printf("Error: %s: Not a directory\n", path);
			else if (count == 0)
				printf("Error: %s: No such file or directory\n", path);
		}

		else {

			if (par_num > 1)
				printf("%s:\n", pars[i]);

			for (uint16_t i = 0; i < count; i++) {

				printf("%s", files[i]);
				for (uint8_t j = FULL_FILE_NAME_SIZE - strlen(files[i]); j > 0; j--)
					printf(" ");

				if (i % 4 == 3)
					printf("\n");
				else if (i < count - 1)
					printf("  |  ");
				free(files[i]);
			}

			if (par_num > 1)
				printf("\n");

			printf("\n");

			free(files);
		}

		free(path);
	}

	free(pars);
}

/* Creates files according to parameters.
 * Input: the command recieved and attributes to the file created (DIRECTORY).
 * Output: none.
 */
static void touch(char* cmd, uint8_t attributes) {

	dir_entry* file = NULL;
	char* path = NULL;
	char* name = NULL;
	char** pars = NULL;
	uint8_t par_num = 0;

	pars = get_parameters(cmd, &par_num);

	if (par_num == 0)
		printf("Error: missing file operand\n");

	else {

		for (uint8_t i = 0; i < par_num; i++) {

			path = generate_path(pars[i]);
			name = get_last_file(path);
			
			if (name != (path + ROOT_LEN + 1)) {
				*(name - 1) = 0;		// remove the created file from the path
				file = create_file(name, path + ROOT_LEN + 1, attributes);
			}
			else {
				*path = 0;				// "empty" path because that wanted dir is the root
				file = create_file(name, path, attributes);
			}

			if (file)
				free(file);

			free(path);
		}

		free(pars);
	}
}

/* Deletes files/directories according to parameters.
 * Input: the command recieved and if it wishes to delete a directory.
 * Output: none.
 */
static void rm(char* cmd, bool dir) {

	dir_entry* file = NULL;
	char* path = NULL;
	char** pars = NULL;
	uint8_t par_num = 0;

	pars = get_parameters(cmd, &par_num);

	if (par_num == 0)
		printf("Error: missing file operand\n");

	else {

		for (uint8_t i = 0; i < par_num; i++) {

			path = generate_path(pars[i]);
			file = get_dir_entry(path + ROOT_LEN + 1, NULL);

			if (file && (file->attributes & DIRECTORY) && !dir)
				printf("Error: %s is a directory\n", path);

			else if (file && !(file->attributes & DIRECTORY) && dir)
				printf("Error: %s is a file\n", path);

			else if (!file)
				printf("Error: %s: No such file or directory\n", path);

			else if (dir)
				delete_directory(path + ROOT_LEN + 1);
			
			else
				delete_file(path + ROOT_LEN + 1);

			if (file)
				free(file);

			free(path);
		}

		free(pars);
	}
}

/* Clears the screen.
 * Input: the command recieved.
 * Output: none.
 */
static void clear(char* cmd) {

	// if there is a parameter
	if (*get_next_parameter(cmd))
		printf("Error: 'clear' command has no parameters\n");

	else
		clean_screen();
}

/* Edits a file content.
 * Input: the command recieved (the file's path).
 * Output: none.
 */
static void edit(char* cmd) {
	
	dir_entry* file = NULL;
	char* path = NULL;
	char* content = NULL;
	uint8_t par_num = count_parameters(cmd);

	if (par_num == 0)
		printf("Error: missing file operand\n");

	else if (par_num != 1)
		printf("Error: too many arguments entered\n");

	else {

		cmd = get_next_parameter(cmd);

		path = generate_path(cmd);
		file = get_dir_entry(path + ROOT_LEN + 1, NULL);

		if (!file)
			printf("Error: %s: No such file or directory\n", path);
		
		else if (file && (file->attributes & DIRECTORY))
			printf("Error: %s is a directory\n", path);

		else {
			printf("%s:\n--------------------------------------------------------------------------------", path);
			content = read_file(path + ROOT_LEN + 1);

			if (!content)
				content = kcalloc(1, SECTOR_SIZE);

			content = edit_string(content);

			edit_file(path + ROOT_LEN + 1, content);

			printf("\n");
			free(content);
		}

		if (file)
			free(file);

		free(path);
	}
}

static void cp(char* cmd) {
	uint8_t par_num = 0;
	char** parameters = get_parameters(cmd, &par_num);
	if (par_num != TWO_PATHS) {
		printf("ERROR! *two arguments expected*\n");
		return;
	}

	if (!strcmp(parameters[1], "/"))
		copy_file("", parameters[1]);
	else
		copy_file(parameters[0], parameters[1]);
}

static void write(char* cmd) {
	uint8_t par_num = 0;
	char str_start = ' ';
	char str_end = ' ';
	char* str = NULL;
	char* path = NULL;
	char* new_content = NULL;
	char* old_content = NULL;
	char** parameters = get_parameters(cmd, &par_num);
	
	if (par_num != TWO_PATHS) {
		printf("ERROR! *two arguments expected*\n");
		return;
	}

	str = parameters[1];
	str_start = *str;
	while (*(str + 1)) { str++; }
	str_end = *str;
	if (str_start != '\"' || str_end != '\"') {
		printf("ERROR! missing text operand\n");
		return;
	}
	*str = 0;
	str = parameters[1];
	str++;

	path = generate_path(parameters[0]) + ROOT_LEN + 1;
	old_content = (char*)read_file(path);

	if (old_content) {
		new_content = kcalloc(1, strlen(old_content) + strlen(str));
		strcat(new_content, old_content);
	}
	else
		new_content = kcalloc(1, strlen(str));
	strcat(new_content, str);

	edit_file(path, new_content);
}

// change file path
static void mv(char* cmd)
{
	char* src_path = NULL;
	//char* dst_path = NULL;
	char** parameters = NULL;
	uint8_t* par_num = kmalloc(sizeof(uint8_t));
	parameters = get_parameters(cmd, par_num);
	if (*par_num != TWO_PATHS) {
		printf("ERROR! *two arguments expected*\n");
		return;
	}
	src_path = generate_path(parameters[0]);
	if (!strcmp(parameters[1], "/"))
		move_file(src_path + ROOT_LEN + 1, "");
	else
		move_file(src_path + ROOT_LEN + 1, parameters[1]);
}

// Prints file content
static void cat(char* cmd)
{
	char* path = NULL;
	char* content = NULL;
	uint8_t par_num = 0;
	char** parameters = get_parameters(cmd, &par_num);
	if (par_num != 1) {
		printf("Error: missing file operand\n");
		return;
	}
	path = generate_path(parameters[0]);
	content = read_file(path + ROOT_LEN + 1);

	if (!content)
		return;
	printf("%s\n", content);
}

// Prints string in the terminal and to files
static void echo(char* cmd)
{
	char str_start = ' ';
	char str_end = ' ';
	char* str = NULL;
	char* path = NULL;
	uint8_t parameters_num = 0;
	char** parameters = get_parameters(cmd, &parameters_num);
	if (parameters_num == 1) {
		str_start = parameters[0][0];
		str = parameters[0];
		while (*(str + 1)) { str++; }
		str_end = *str;
		if (str_start != '\"' || str_end != '\"') {
			printf("ERROR! missing text operand\n");
			return;
		}
		*str = 0;
		str = parameters[0];
		str++;
		printf("%s\n", str);
	}
	else if (parameters_num == 3)
	{
		if (strcmp(parameters[1], ">")) {
			printf("ERROR!\n");
			return;
		}

		str_start = parameters[0][0];
		str = parameters[0];
		while (*(str + 1)) { str++; }
		str_end = *str;
		if (str_start != '\"' || str_end != '\"') {
			printf("ERROR! missing text operand\n");
			return;
		}
		*str = 0;
		str = parameters[0];
		str++;
		path = generate_path(parameters[2]);
		edit_file(path + ROOT_LEN + 1, str);
	}
}

static void time(char* cmd) {

	// if there is a parameter
	if (*get_next_parameter(cmd))
		printf("Error: 'time' command has no parameters\n");

	else
		printf("%s\n", ttoa(read_rtc()));
}

static void date(char* cmd) {

	// if there is a parameter
	if (*get_next_parameter(cmd))
		printf("Error: 'date' command has no parameters\n");

	else
		printf("%s\n", dtoa(read_rtc()));
}

// Executes a command
static void execute_command(char* cmd) {
	if (strcmptil(cmd, CD, SPACE)) {
		cd(cmd);
	}
	else if (strcmptil(cmd, LS, SPACE)) {
		ls(cmd);
	}
	else if (strcmptil(cmd, TOUCH, SPACE)) {
		touch(cmd, 0);
	}
	else if (strcmptil(cmd, MKDIR, SPACE)) {
		touch(cmd, DIRECTORY);
	}
	else if (strcmptil(cmd, MV, SPACE)) {
		mv(cmd);
	}
	else if (strcmptil(cmd, CAT, SPACE)) {
		cat(cmd);
	}
	else if (strcmptil(cmd, ECHO, SPACE)) {
		echo(cmd);
	}
	else if (strcmptil(cmd, RM, SPACE)) {
		rm(cmd, false);
	}
	else if (strcmptil(cmd, RMDIR, SPACE)) {
		rm(cmd, true);
	}
	else if (strcmptil(cmd, CLEAR, SPACE)) {
		clear(cmd);
	}
	else if (strcmptil(cmd, EDIT, SPACE)) {
		edit(cmd);
	}
	else if (strcmptil(cmd, CP, SPACE)) {
		cp(cmd);
	}
	else if (strcmptil(cmd, WRITE, SPACE)) {
		write(cmd);
	}
	else if (strcmptil(cmd, TIME, SPACE)) {
		time(cmd);
	}
	else if (strcmptil(cmd, DATE, SPACE)) {
		date(cmd);
	}
	else if (!(*cmd)) {}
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

	initialize_screen(vmmngr_map_page(NULL, SCREEN_BLOCKS, 0));
	clean_screen();

	while (true) {

		printf("%s>", _cur_path);
		cmd = read_string();
		execute_command(cmd);
		free(cmd);
	}
}