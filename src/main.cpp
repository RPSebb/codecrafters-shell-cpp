#include "utils.hpp"
#include "shell.hpp"
#include <iostream>
#include <fstream>
#include <span>

int main() {
	// Flush after every std::cout / std:cerr
	std::cout << std::unitbuf;
	std::cerr << std::unitbuf;

	using_history();

	rl_completion_append_character = '\0';
	rl_attempted_completion_function = builtin_completion;
	get_env_executables();

	const char* histfile = std::getenv("HISTFILE");
	if(histfile) {
		history_exit_index = read_history(histfile);
	}

	while(true) {

		char* input = readline("$ ");
		// record_input(input);
		if(*input) add_history(input);

		std::vector<Command> commands = parse_input(input);

		if(commands.empty()) { if(input) free(input); continue; }
		
		exec_commands(commands);
		if(input) free(input);
	}
}