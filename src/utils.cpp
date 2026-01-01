#include "utils.hpp"

// std::vector<std::string_view> split(const std::string& line, const std::string_view delim) {
// 	return line 
//         | std::views::split(delim)
//         // | std::views::filter([](auto&& rng) { return !rng.empty(); })
//         | std::ranges::to<std::vector<std::string_view>>();
// }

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