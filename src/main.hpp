#include <string>
#include <vector>

std::vector<std::string> split(const std::string& line, const std::string& delim);
std::string join(std::vector<std::string>& args, const std::string& delim, int start = 0);
std::string echo(std::vector<std::string>& args);
std::string type(std::vector<std::string>& args);
std::string exit(std::vector<std::string>& args);