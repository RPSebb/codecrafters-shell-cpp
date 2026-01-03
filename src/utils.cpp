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

// if (c == '\0') break;

// // On calcule l'état actuel une seule fois
// bool insideAnyQuote = (singleQuotes || doubleQuotes);

// // 1. Les caractères "Spéciaux" qui ne sont PAS du texte quand on est "hors quote"
// if (c == '\'' && !doubleQuotes) {
//     singleQuotes = !singleQuotes;
// } 
// else if (c == '"' && !singleQuotes) {
//     doubleQuotes = !doubleQuotes;
// } 
// else if (c == ' ' && !insideAnyQuote) {
//     if (!a.empty()) { v.push_back(a); a = ""; }
// } 
// // 2. Le reste est considéré comme du texte (Contenu)
// else {
//     // C'est ici que tu mettras : if (doubleQuotes) { interpret(); }
//     a += c;
// }

std::vector<std::string> parse_input(const std::string& line) {

    std::vector<std::string> v;
    std::string a;
    bool inSingleQuote = false;
    bool inDoubleQuote = false;
    bool escape = false;

    for(size_t i = 0; ; i++) {
        char c = line[i];

        // push on end of string, exit
        if(c == '\0') { break; }

        if(inSingleQuote) {
            if(c == '\'') { inSingleQuote = false; }
            else { a += c; }
        } 
        else if(inDoubleQuote) {
            if(c == '"') { inDoubleQuote = false;}
            else { a += c; }
        } 
        else {
            if(escape) { a += c; escape = false; }
            else if(c == '\\') { escape = true; }
            else if(c == '\'') { inSingleQuote = true; }
            else if(c == '"')  { inDoubleQuote = true; }
            else if(c == ' ')  {
                if(!a.empty()) {
                    v.push_back(a);
                    a = "";
                }
            } 
            else { a += c; }
        }
    }

    if(!a.empty()) { v.push_back(a); }
    return v;
}