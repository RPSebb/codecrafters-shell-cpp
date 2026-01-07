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
	std::streambuf* cerrbuf = std::cerr.rdbuf();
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
			else if(*it == "2>") {
				argsEnd = it;
				it++;
				if(it != inputs.end()) {
					out.open(*it);
					std::cerr.rdbuf(out.rdbuf());
				}
				break;
			}
		}

		std::span<std::string> args(inputs.begin(), argsEnd);
	
		if(shell::is_builtin(command)) {
			shell::exec_builtin(args);
		}
		else if(auto result = shell::find_in_path(command)) {
			std::string path = result.value().string();
			shell::exec_external(path, args);
		}
		else {
			std::cerr << input << ": command not found" << std::endl;
		}

		if(out.is_open()) {
    		out.close();
		}
		std::cout.rdbuf(coutbuf);
		std::cerr.rdbuf(coutbuf);
	}
}