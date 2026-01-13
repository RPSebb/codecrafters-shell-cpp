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
	inline constexpr char path_delimiter = ';';
#else
	inline constexpr char path_delimiter = ':';
#endif

enum class FD { Stdout, Stderr, None };
enum class Mode { Trunc, Append };

inline const std::unordered_map<std::string, FD> fd_map = {
	{">",  	FD::Stdout},
	{"1>",  FD::Stdout},
	{">>",  FD::Stdout},
	{"1>>", FD::Stdout},
	{"2>",  FD::Stderr},
	{"2>>", FD::Stderr}
};

inline const std::unordered_map<std::string, Mode> mode_map = {
	{">",  	Mode::Trunc  },
	{"1>",  Mode::Trunc  },
	{">>",  Mode::Append },
	{"1>>", Mode::Append },
	{"2>",  Mode::Trunc  },
	{"2>>", Mode::Append }
};

struct Command {
	std::vector<std::string> args;
	FD fd = FD::None;
	Mode mode = Mode::Trunc;
	std::string file = "";

	void clear() {
		args.clear();
		fd = FD::None;
		mode = Mode::Trunc;
		file.clear();
	}
};

int cd  (std::span<std::string> args);
int echo(std::span<std::string> args);
int exit(std::span<std::string> args);
int history(std::span<std::string> args);
int pwd (std::span<std::string> args);
int type(std::span<std::string> args);

inline std::unordered_map<std::string_view, int(*)(std::span<std::string>)> builtin_functions{
	{"cd"  ,   	&cd},
	{"echo", 	&echo},
	{"exit", 	&exit},
	{"history", &history},
	{"pwd" ,  	&pwd},
	{"type", 	&type}
};

inline const std::vector<std::string> builtin_names = {"cd", "echo", "exit", "history", "pwd", "type"};
inline std::vector<std::string> executables;
inline int history_index = history_base;
inline int history_exit_index = history_base;

void get_env_executables();
bool is_builtin(std::string_view name);
int exec_commands(std::span<Command> commands);
std::vector<Command> parse_input(const char* input);
char** builtin_completion(const char* text, int start, int end);
std::expected<fs::path, std::string> find_in_path(std::string_view command);

#if defined(__APPLE__) && defined(__MACH__)
    int read_history_apple(std::string_view filename);
    int write_history_apple(std::string_view filename);

    #undef read_history
    #define read_history(path) read_history_apple(path)

    #undef write_history
    #define write_history(path) write_history_apple(path)
#endif

int _append_history(int quantity, std::string_view filename);

#undef append_history
#define append_history(nelements, path) _append_history(nelements, path)