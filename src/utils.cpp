#include "utils.hpp"

std::vector<std::string_view> split(const std::string& line, std::string_view delim) {
    return line 
        | std::views::split(delim)
        | std::views::transform([](auto&& rng) {
            return std::string_view(rng.begin(), rng.end());
        })
        | std::ranges::to<std::vector<std::string_view>>();
}

std::string join(std::span<std::string> args, const std::string_view delim, int start) {
	std::string resultat;

	for(const auto& arg : args | std::views::drop(start)) {
		if(!resultat.empty()) resultat += delim;
        resultat += arg;
    }
    return resultat;
}

std::vector<std::string> parse_input(const std::string& line) {

    std::vector<std::string> v;
    std::string a;
    int quotes = 0;

    for(size_t i = 0; ; i++) {
        char c = line[i];
        // end of quote capture
        if(c == '\'') {
            quotes = 1 - quotes;
            continue;
        }
        
        // space not inside quote
        if(c == ' ' && quotes == 0) {
            if(!a.empty()) {
                v.push_back(a);
                a = "";
            }
            continue;
        }
        // end of string capture
        if(c == '\0') {
            if(!a.empty()) {
                v.push_back(a);
                a = "";
            }
            break;
        }

        a += c;
    }

    return v;
}