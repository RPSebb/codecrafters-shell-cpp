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
    bool inSingleQuote = false;
    bool inDoubleQuote = false;
    bool escape = false;

    for(char c : line) {
        if(c == '\0') { break; }

        if(inSingleQuote) {
            if(c == '\'') { inSingleQuote = false; }
            else { a += c; }
        }
        else if(inDoubleQuote) {
            if(escape) { 
                escape = false;
                if(c != '"' && c != '\\' && c != '$' && c != '`') {
                    a += '\\';
                }
                a += c;
            }
            else if(c == '\\') { escape = true; }
            else if(c == '"') { inDoubleQuote = false;}
            else { a += c; }
        } 
        else {
            if(escape) { escape = false; a += c; }
            else if(c == '\\') { escape = true; }
            else if(c == '\'') { inSingleQuote = true; }
            else if(c == '"')  { inDoubleQuote = true; }
            else if(c == ' ')  { if(!a.empty()) { v.push_back(a); a.clear(); } } 
            else { a += c; }
        }
    }

    if(!a.empty()) { v.push_back(a); }
    return v;
}