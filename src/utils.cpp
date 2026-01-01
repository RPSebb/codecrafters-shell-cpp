#include "utils.hpp"

std::vector<std::string_view> split(const std::string& line, std::string_view delim) {
    return line 
        | std::views::split(delim)
        | std::views::transform([](auto&& rng) {
            return std::string_view(rng.begin(), rng.end());
        })
        | std::ranges::to<std::vector<std::string_view>>();
}

std::string join(std::span<std::string_view> args, const std::string_view delim, int start) {
	std::string resultat;

	for(const auto& arg : args | std::views::drop(start)) {
		if(!resultat.empty()) resultat += delim;
        resultat += arg;
    }
    return resultat;
}

std::vector<std::string_view> parse_input(const std::string& line) {

    std::vector<std::string_view> v;
    std::string_view view = line;
    int quotes = 0;
    size_t start = 0;

    for(size_t i = 0; ; i++) {
        // end of quote capture
        if(line[i] == '\'') {
            if(i > start) {
                v.push_back(view.substr(start, i - start));
            }
            quotes = 1 - quotes;
            start = i + 1;
        }
        // space capture
        if(line[i] == ' ' && quotes == 0) {
            if(i > start) {
                v.push_back(view.substr(start, i - start));
            }
            start = i + 1;
        }
        // end of string capture
        if(line[i] == '\0') {
            if(i > start) {
                v.push_back(view.substr(start, i - start));
            }
            break;
        }
    }

    return v;
}