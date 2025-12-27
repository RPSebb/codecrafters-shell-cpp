#include <iostream>
#include <algorithm>
#include <array>
#include <cctype>
#include <iterator>
#include <ranges>
#include <string_view>
#include <unordered_map>
#include <sstream>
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

	for(const auto& arg : args | std::views::drop(start)) {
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

	std::string command = args.size() > 1 ? args[1] : "";
	std::string message = command + ": not found";

	if(repertoire.contains(command)) {
		message = command + " is shell builtin";
	} else {
		auto result = find_in_path(command);

		if(result) {
			message = command + " is " + result->string();
		}
	}

	std::cout << message << std::endl;
	return "";
}

std::expected<fs::path, std::string> find_in_path(std::string_view command) {
    const char* path_env = std::getenv("PATH");
    if (!path_env) return std::unexpected("PATH non défini");

    std::string_view path_view(path_env);
    
#ifdef _WIN32
    char delimiter = ';';
#else
    char delimiter = ':';
#endif

    // On itère sur les dossiers du PATH un par un
    // std::views::split ne crée pas de nouvelles strings, c'est très léger
    for (const auto& word : std::views::split(path_view, delimiter)) {
        // On construit le chemin potentiel : dossier + "/" + commande
        fs::path dir(std::string_view(&*word.begin(), std::ranges::distance(word)));
        fs::path potential_path = dir / command;

        // On demande au système : "Est-ce que CE fichier précis existe ?"
        if (fs::exists(potential_path) && !fs::is_directory(potential_path)) {
            return potential_path; // Trouvé ! On s'arrête ici.
        }
    }

    return std::unexpected("Commande non trouvée");
}

std::string exit(std::vector<std::string>& args) {
	std::exit(0);
	return "";
}