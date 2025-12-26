#include <iostream>
#include <algorithm>
#include <array>
#include <cctype>
#include <iterator>
#include <ranges>
#include <string_view>
#include <unordered_map>
#include "main.hpp"

std::unordered_map<std::string, std::string(*)(std::vector<std::string>&)> repertoire{
	{"echo", &echo},
	{"type", &type},
	{"exit", &exit}
};

int main() {
	// Flush after every std::cout / std:cerr
	std::cout << std::unitbuf;
	std::cerr << std::unitbuf;

	while(true) {

		std::cout << "$ ";
		std::string input;
		std::getline(std::cin, input);
		
		std::vector<std::string> splitInput = split(input, " ");

		if(repertoire.contains(splitInput[0])) {
			repertoire[splitInput[0]](splitInput);
		} else {
			std::cout << input << ": command not found" << std::endl;
		}
	}
}

std::vector<std::string> split(const std::string& line, const std::string& delim) {
	return line | std::views::split(delim) | std::ranges::to<std::vector<std::string>>();
}

std::string join(std::vector<std::string>& args, const std::string& delim, int start) {
	std::string resultat;

	for (const auto& arg : args | std::views::drop(start)) {
		if(!resultat.empty()) resultat += delim;
        resultat += arg;
    }
    return resultat;
}

std::string echo(std::vector<std::string>& args) {
	std::cout << join(args, " ", 1) << std::endl;
	return "";
}

std::string type(std::vector<std::string>& args) {
	if(args.size() > 1) {
		if(repertoire.contains(args[1])) {
			std::cout << args[1] + " is a shell builtin" << std::endl;
		} else {
			std::cout << args[1] + ": not found" << std::endl;
		}
	} else {
		std::cout << ": not found" << std::endl;
	}
	return "";
}

std::string exit(std::vector<std::string>& args) {
	std::exit(0);
	return "";
}