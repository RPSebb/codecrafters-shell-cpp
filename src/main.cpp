#include "utils.hpp"
#include "shell.hpp"
#include <iostream>
#include <fstream>
#include <span>

int main() {
	// Flush after every std::cout / std:cerr
	std::cout << std::unitbuf;
	std::cerr << std::unitbuf;

	std::streambuf* coutbuf = std::cout.rdbuf(); 
	std::ofstream out;
	while(true) {

		std::cout << "$ ";
		std::string input;
		std::getline(std::cin, input);

		std::vector<std::string> inputs = parse_input(input);
		if(inputs.empty()) { continue; }
		
		std::string_view command = inputs[0];

		auto argsEnd = inputs.end();

		for(auto it = inputs.begin(); it != inputs.end(); ++it) {
			if(*it == ">" || *it == "1>") {
				argsEnd = it;
				it++;
				if(it != inputs.end()) {
					out.open(*it);
					std::cout.rdbuf(out.rdbuf());
				}
				break;
			}
		}

		std::span<std::string> args(inputs.begin() + 1, argsEnd);

		// std::println("command: {}\nargs: {}\noutput: {}", args[0], args, out.is_open() ? *(argsEnd + 1) : "stdout");
		if(shell::is_builtin(command)) {

			shell::exec_builtin(command, args);

		}
		else if(auto result = shell::find_in_path(command)) {

			shell::exec_external(result.value(), args);

		}
		else {

			std::cout << input << ": command not found" << std::endl;
		}

		if(out.is_open()) {
    		out.close();
		}
		std::cout.rdbuf(coutbuf);
	}
}