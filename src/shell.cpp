#include "shell.hpp"
#include "utils.hpp"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <spawn.h>
#include <sys/fcntl.h>
#include <charconv>
#include <fstream>

int cd(std::span<std::string> args) {

	std::error_code ec;
	if(args[1] == "~" ) { fs::current_path(std::getenv("HOME"), ec); }
	else { fs::current_path(args[1], ec); }
	if(ec) { std::cerr << "cd: " << args[1] << ": " << ec.message() << std::endl; }

	return 0;
}

int echo(std::span<std::string> args) {
	std::cout << join(args, " ", 1) << std::endl;
	return 0;
}

int exit(std::span<std::string> args) {
	std::exit(0);
	return 0;
}

inline int history_index = history_base;

#if defined(__APPLE__) && defined(__MACH__)
int read_history_apple(std::string_view filename) {
	std::ifstream file(filename.data());
	for(std::string line; std::getline(file, line);) {
		if(!line.empty())
			add_history(line.c_str());
	}

	return 0;
}

int write_history_apple(std::string_view filename) {
	std::ofstream out(filename.data(), std::ios::out | std::ios::trunc);
    if(!out) return -1;

	int index = history_base;
	while(const HIST_ENTRY* entry = history_get(index++)) {
		out << entry->line << '\n';
	}

    return 0;
}

int append_history_apple(int quantity, std::string_view filename) {
	std::ofstream out(filename.data(), std::ios::out | std::ios::app);
    if(!out) return -1;

    // int index = history_base + history_length - std::min(history_length, quantity);
	while(const HIST_ENTRY* entry = history_get(history_index)) {
		out << entry->line << '\n';
		++history_index;
	}
	return 0;
}


#define read_history(path) read_history_apple(path)
#define write_history(path) write_history_apple(path)
#define append_history(nelements, path) append_history_apple(nelements, path)
#endif

int append_history_(int quantity, std::string_view filename) {
	std::ofstream out(filename.data(), std::ios::out | std::ios::app);
    if(!out) return -1;

    // int index = history_base + history_length - std::min(history_length, quantity);
	while(const HIST_ENTRY* entry = history_get(history_index)) {
		out << entry->line << '\n';
		++history_index;
	}
	return 0;
}

int show_history(int& quantity) {
	int index = history_base + history_length - std::min(history_length, quantity);
	while(const HIST_ENTRY* entry = history_get(index)) {
		printf("    %d %s\n", index, entry->line);
		++index;
	}
	return 0;
}

int history(std::span<std::string> args) {
	int quantity = 5;
	
	bool read_from_file = false;
	bool append_to_file = false;
	bool write_to_file = false;

	for(int i = 1; i < args.size(); ++i) {
		std::string_view arg = args[i];
		if(read_from_file) {
			return read_history(arg.data());
		}
		else if(write_to_file) {
			return write_history(arg.data());
		}
		else if(append_to_file) {
			return append_history_(history_length, arg.data());
		}
		else if(arg == "-r") {
			read_from_file = true;
		}
		else if(arg == "-w") {
			write_to_file = true;
		}
		else if(arg == "-a") {
			append_to_file = true;
		}
		else {
			int q = 0;
			auto [ptr, ec] = std::from_chars(args[1].data(), args[1].data() + args[1].size(), q);
			if(ec == std::errc{}) {
				if(q > 0) quantity = q;
			}
		}
	}

	return show_history(quantity);
}

int pwd(std::span<std::string> args) {
	std::error_code ec;
	auto path = fs::current_path(ec);

	if(ec) { std::cerr << "Erreur pwd : " << ec.message() << std::endl; }
	else { std::cout << path.string() << std::endl; }
	return 0;
}

int type(std::span<std::string> args) {
	
	std::string command = args.size() > 1 ? args[1].data() : "";
	std::string message = command + ": not found";
	
	if(is_builtin(command)) { message = command + " is a shell builtin"; }
	else {
		auto result = find_in_path(command);
		if(result) { message = command + " is " + result->string(); }
	}
	
	std::cout << message << std::endl;
	return 0;
}

bool is_builtin(std::string_view name) {
    return builtin_functions.contains(name);
}

bool is_executable(fs::file_status& status) {
	return (status.permissions() & (fs::perms::owner_exec | fs::perms::group_exec | fs::perms::others_exec)) != fs::perms::none;
}

std::expected<fs::path, std::string> find_in_path(std::string_view command) {

	const char* start = std::getenv("PATH");
	if(!start) return std::unexpected("PATH non défini");
	
	for(const char* current = start; ; current++) {
		if(*current != path_delimiter && *current != '\0') { continue; }
		if(current != start) {
			fs::path path;
			path.assign(start, current); 
			path /= command;

			std::error_code ec;
			fs::file_status status = fs::status(path, ec);
			if(!ec && fs::is_regular_file(status) && is_executable(status)) {
				return path;
			}
		}

		if(*current == '\0') break;
		start = current + 1;
	}

	return std::unexpected("Commande non trouvée");
}

std::vector<Command> parse_input(const char* input) {

	std::vector<Command> commands;
	Command command;
	std::string buffer;
	bool inSingleQuote = false;
	bool inDoubleQuote = false;
	bool captureOutput = false;
	bool escape = false;

	// for(char c : input) {
	for(const char* p = input; *p; ++p) {
    	char c = *p;
		if(inSingleQuote) {
			if(c == '\'') { inSingleQuote = false; }
			else { buffer += c; }
		}
		else if(inDoubleQuote) {
			if(escape) { 
				escape = false;
				if(c != '"' && c != '\\' && c != '$' && c != '`') {
					buffer += '\\';
				}
				buffer += c;
			}
			else if(c == '\\') { escape = true; }
			else if(c == '"') { inDoubleQuote = false;}
			else { buffer += c; }
		} 
		else {
			if(escape) { escape = false; buffer += c; }
			else if(c == '\\') { escape = true; }
			else if(c == '\'') { inSingleQuote = true; }
			else if(c == '"')  { inDoubleQuote = true; }
			else if(c == ' ')  { 
				if(buffer.empty()) { continue; }
				if(captureOutput) {
					command.file = buffer;
					captureOutput = false;
					commands.push_back(command);
					command.clear();
				}
				else if(buffer ==  ">" || buffer == "1>"
					 || buffer == ">>" || buffer == "1>>"
					 || buffer == "2>" || buffer == "2>>"
				) {
					command.fd = fd_map.at(buffer);
					command.mode = mode_map.at(buffer);
					captureOutput = true;
				}
				else if(buffer == "|") {
					commands.push_back(command);
					command.clear();
				}
				else {
					command.args.push_back(buffer);
				}
				buffer.clear();
			}
			else { buffer += c; }
		}
	}

	if(!buffer.empty()) {
		if(captureOutput) {
			command.file = buffer;
		}
		else {
			command.args.push_back(buffer);
		}
	}

	if(!command.args.empty()) {
		commands.push_back(command);
	}

	return commands;
}

void get_env_executables() {
	const static char* start = std::getenv("PATH");

	if(!start) return;

	std::set<std::string> unique_execs;
	unique_execs.insert(builtin_names.begin(), builtin_names.end());

	for(const char* current = start; ; current++) {
		if(*current != path_delimiter && *current != '\0') { continue; }
		if(current != start) {
			std::string path(start, current);

			for(std::error_code ec; const auto& entry : fs::directory_iterator(path, ec)) {
				fs::file_status status = fs::status(entry.path(), ec);
				if(!ec && entry.is_regular_file() && is_executable(status)) {
					unique_execs.insert(entry.path().filename().string());
				}
			}
		}

		if(*current == '\0') break;
		start = current + 1;
	}

	executables.assign(unique_execs.begin(), unique_execs.end());
}

// state = 0 c'est la premiere fois que l'on recherche ce mot
// on passe l'index a 0 pour chercher parmis toute la liste
// a chaque fois que l'on trouve un mot correspond on sort de la fonction
// state s'incrémente et on appel la fonction de nouveau
// on reprend la recherche a partir de l'index
char* executable_generator(const char* text, int state) {
    static size_t index;		// garde sa valeur apres appel de fonction
    if(state == 0) index = 0; 	// premier appel pour ce mot

    while(index < executables.size()) {
        const std::string& name = executables[index++]; // recupère mot et incrémente index
        if(name.rfind(text, 0) == 0)
            return strdup(name.c_str());
    }
    return nullptr;
}

char** builtin_completion(const char* text, int start, int end) {
	// appel la fonction de check tant que l'on ne recoit pas un nullptr
	return rl_completion_matches(text, executable_generator);
}

int exec_commands(std::span<Command> commands) {

	int p[2];
    int previous_out = -1;
    std::vector<pid_t> pids;

	for(int i = 0; i < commands.size(); ++i) {
        Command& command = commands[i];

        if(is_builtin(command.args[0]) && commands.size() == 1) {
			int saved = -1;
			int flux = -1;
			if(command.fd != FD::None) {
				flux = command.fd == FD::Stdout ? STDOUT_FILENO : STDERR_FILENO;
				saved = dup(flux);
                int mode = command.mode == Mode::Append ? O_APPEND : O_TRUNC;
                int fd = open(command.file.c_str(), O_WRONLY | O_CREAT | mode, 0644);
                dup2(fd, flux);
                close(fd);
            }
            builtin_functions[command.args[0]](command.args);
			if(flux != -1) {
				dup2(saved, flux);
				close(saved);
			}
			break;
        }

        bool first = (i == 0);
        bool last = (i == commands.size() - 1);

        if(!last) { pipe(p); }

        pid_t pid = fork();

        if(pid == 0) {
            if(i > 0) {
                dup2(previous_out, STDIN_FILENO);
                close(previous_out);
            }
            if(command.fd != FD::None) {
                int flux = command.fd == FD::Stdout ? STDOUT_FILENO : STDERR_FILENO;
                int mode = command.mode == Mode::Append ? O_APPEND : O_TRUNC;
                int fd = open(command.file.c_str(), O_WRONLY | O_CREAT | mode, 0644);
                dup2(fd, flux);
                close(fd);
            }
            if(i < commands.size() - 1) {
                close(p[0]);
                dup2(p[1], STDOUT_FILENO);
                close(p[1]);
            }

            if(is_builtin(command.args[0])) {
                builtin_functions[command.args[0]](command.args);
                _exit(0);
            } 
            else if(auto result = find_in_path(command.args[0])) {
				std::string path = result.value().string();
                std::vector<char *> args;
                for(std::string& arg : command.args) {
                    args.push_back(arg.data());
                }
                args.push_back(nullptr);
                execv(path.c_str(), args.data());
            }
			else {
				std::cerr << command.args[0] + ": command not found" << std::endl;
			}
            _exit(127);
        }
        else {
            pids.push_back(pid);
            if(!first) {
                close(previous_out);
            }
            
            if(!last) {
                close(p[1]);
                previous_out = p[0];
            }
        }
    }

    for(pid_t pid : pids) {
        waitpid(pid, NULL, 0);
    }

    return 0;
}