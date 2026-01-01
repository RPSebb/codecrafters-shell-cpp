
#include <string>
#include <vector>
#include <ranges>
#include <string_view>

std::vector<std::string_view> split(const std::string& line, const std::string_view delim);
std::string join(std::span<std::string_view> args, const std::string_view delim, int start = 0);
std::vector<std::string_view> parse_input(const std::string& line);