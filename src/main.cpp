#include "utils.hpp"
#include "shell.hpp"
#include <iostream>
#include <fstream>
#include <span>

int main() {
	// Flush after every std::cout / std:cerr
	std::cout << std::unitbuf;
	std::cerr << std::unitbuf;

	// std::streambuf* coutbuf = std::cout.rdbuf();
	// std::streambuf* cerrbuf = std::cerr.rdbuf();
	// std::ofstream out;

	rl_completion_append_character = '\0';
	rl_attempted_completion_function = builtin_completion;
	get_env_executables();

	while(true) {

		char* input = readline("$ ");

		std::vector<Command> commands = parse_input(input);

		if(commands.empty()) { if(input) free(input); continue; }
		
		exec_commands_full(commands);
		// for(Command command : commands) {
			
		// 	if(command.redirection.flux != Redirection::Flux::None) {
		// 		std::ios::openmode mode = std::ios::out;
		// 		if(command.redirection.mode == Redirection::Mode::Append)
		// 			mode |= std::ios::app;
		// 		else
		// 			mode |= std::ios::trunc;
	
		// 		out.open(command.redirection.output, mode);
	
		// 		if(command.redirection.flux == Redirection::Flux::Stdout)
		// 			std::cout.rdbuf(out.rdbuf());
		// 		else
		// 			std::cerr.rdbuf(out.rdbuf());
		// 	}
	
		// 	if(is_builtin(command.args[0])) {
		// 		exec_builtin(command.args);
		// 	}
		// 	else if(auto result = find_in_path(command.args[0])) {
		// 		std::string path = result.value().string();
		// 		exec_external(path, command.args);
		// 	}
		// 	else {
		// 		std::cerr << input << ": command not found" << std::endl;
		// 	}
	
		// 	if(out.is_open()) out.close();
	
		// 	std::cout.rdbuf(coutbuf);
		// 	std::cerr.rdbuf(coutbuf);
		// }
		
		if(input) free(input);
	}
}