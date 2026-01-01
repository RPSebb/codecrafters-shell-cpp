#include "utils.hpp"
#include "shell.hpp"
#include <iostream>

int main() {
	// Flush after every std::cout / std:cerr
	std::cout << std::unitbuf;
	std::cerr << std::unitbuf;

	while(true) {

		std::cout << "$ ";
		std::string input;
		std::getline(std::cin, input);
		// std::vector<std::string_view> args = split(input, " ");
		std::vector<std::string_view> args = parse_input(input);
		
		// std::print("{}", args); break;
		if(args.empty()) { continue; }

		if(shell::is_builtin(args[0])) {

			shell::exec_builtin(args);

		} else if(auto result = shell::find_in_path(args[0])) {

			shell::exec_external(result.value(), args);

		} else {

			std::cout << input << ": command not found" << std::endl;
		}
	}
}