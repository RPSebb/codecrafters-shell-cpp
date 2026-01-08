#include <unordered_map>
#include <filesystem>
#include <expected>
#include <ranges>
#include <string_view>
#include <vector>
#include <readline/readline.h>
#include <readline/history.h>
#include <set>

namespace fs = std::filesystem;

#ifdef _WIN32
	static constexpr char path_delimiter = ';';
#else
	static constexpr char path_delimiter = ':';
#endif

struct Redirection {
	enum class Flux { Stdout, Stderr, None };
	enum class Mode { Trunc, Append };

	Flux flux;
	Mode mode;
	std::string output = "";
};

static const std::unordered_map<std::string, Redirection> redirection_map = {
	{">",  	Redirection{ Redirection::Flux::Stdout, Redirection::Mode::Trunc  }},
	{"1>",  Redirection{ Redirection::Flux::Stdout, Redirection::Mode::Trunc  }},
	{">>",  Redirection{ Redirection::Flux::Stdout, Redirection::Mode::Append }},
	{"1>>", Redirection{ Redirection::Flux::Stdout, Redirection::Mode::Append }},
	{"2>",  Redirection{ Redirection::Flux::Stderr, Redirection::Mode::Trunc  }},
	{"2>>", Redirection{ Redirection::Flux::Stderr, Redirection::Mode::Append }}
};

struct Command {
	std::vector<std::string> args;
	Redirection redirection = Redirection{ Redirection::Flux::None };

	void clear() {
		args.clear();
		redirection.flux = Redirection::Flux::None;
		redirection.output.clear();
	}
};

// BUILTIN
int echo(std::span<std::string> args);
int type(std::span<std::string> args);
int pwd (std::span<std::string> args);
int cd  (std::span<std::string> args);
int exit(std::span<std::string> args);
//

std::expected<fs::path, std::string> find_in_path(std::string_view command);

inline static std::unordered_map<std::string_view, int(*)(std::span<std::string>)> builtin_functions{
	{"echo", &echo},
	{"type", &type},
	{"pwd" ,  &pwd},
	{"cd"  ,   &cd},
	{"exit", &exit}
};

inline static const std::vector<std::string> builtin_names = {"echo", "type", "pwd", "cd", "exit"};
inline std::vector<std::string> executables;

bool is_builtin(std::string_view name);
int exec_builtin(std::span<std::string> args);
int exec_external(std::string path, std::span<std::string> args);
std::vector<Command> parse_input(const char* input);
char** builtin_completion(const char* text, int start, int end);
void get_env_executables();