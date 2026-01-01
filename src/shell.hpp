#include <unordered_map>
#include <filesystem>
#include <expected>
#include <ranges>
#include <string_view>

namespace fs = std::filesystem;

namespace shell {

	#ifdef _WIN32
		static constexpr char delimiter = ';';
	#else
		static constexpr char delimiter = ':';
	#endif

	// BUILTIN
	int echo(std::span<std::string_view> args);
	int type(std::span<std::string_view> args);
	int pwd(std::span<std::string_view> args);
	int cd(std::span<std::string_view> args);
	int exit(std::span<std::string_view> args);
	//
	
	std::expected<fs::path, std::string> find_in_path(std::string_view command);
	
	inline std::unordered_map<std::string_view, int(*)(std::span<std::string_view>)> builtin_functions{
		{"echo", &echo},
		{"type", &type},
		{"pwd" ,  &pwd},
		{"cd"  ,   &cd},
		{"exit", &exit}
	};
	
	bool is_builtin(std::string_view name);
	int exec_builtin(std::span<std::string_view> args);
	int exec_external(fs::path& path, std::span<std::string_view> args);
}