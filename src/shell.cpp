#include "shell.hpp"
#include "utils.hpp"
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

namespace shell {

	int echo(std::span<std::string> args) {
		std::cout << join(args, " ", 1) << std::endl;
		return 0;
	}
	
	int type(std::span<std::string> args) {
		
		std::string command = args.size() > 1 ? args[1].data() : "";
		std::string message = command + ": not found";
		
		if(is_builtin(command)) {
			message = command + " is a shell builtin";
		} else {
			auto result = find_in_path(command);
			
			if(result) {
				message = command + " is " + result->string();
			}
		}
		
		std::cout << message << std::endl;
		return 0;
	}
	
	int pwd(std::span<std::string> args) {
		std::error_code ec;
		auto path = fs::current_path(ec);

		if(ec) {
			std::cerr << "Erreur pwd : " << ec.message() << std::endl;
		} else {
			std::cout << path.string() << std::endl;
		}
		return 0;
	}

	int cd(std::span<std::string> args) {

		std::error_code ec;
		// std::string_view dir = args[1] == "~" ? std::getenv("PATH") : args[1];
		// fs::current_path(dir, ec);
		if(args[1] == "~" ) {
			fs::current_path(std::getenv("HOME"), ec);
		} else {
			fs::current_path(args[1], ec);
		}
		if(ec) {
			std::cerr << "cd: " << args[1] << ": " << ec.message() << std::endl;
		}

		return 0;
	}
	
	int exit(std::span<std::string> args) {
		std::exit(0);
		return 0;
	}
	
	bool is_builtin(std::string_view name) {
		return builtin_functions.contains(name);
	}
	
	int exec_builtin(std::span<std::string> args) {
		// std::println("command: {}, args: {}", args[0], std::span<std::string>(args.begin() + 1, args.end()));
		return builtin_functions[args[0]](args);
	}

    int exec_external(std::string path, std::span<std::string> args) {
		// std::println("execv({}, {})", path, args);
		int pipefd[2];
		if(pipe(pipefd) == -1) { perror("pipe"); return 1; }

        std::vector<char*> c_args;
		c_args.reserve(args.size() + 1);

        for(std::string& arg : args) {
			c_args.push_back(arg.data());
        }
        c_args.push_back(nullptr);

        pid_t pid = fork();

		if(pid == -1) { perror("fork"); return 1; }

		if(pid == 0) {
			// --- L'ENFANT ---
			close(pipefd[0]);          // L'enfant ne lit pas, il ferme le côté lecture
			if(		dup2(pipefd[1], STDOUT_FILENO) == -1
				// || 	dup2(pipefd[1], STDERR_FILENO) == -1
			) {
				perror("dup2");
				_exit(127);
			}

			close(pipefd[1]);

			execv(path.c_str(), c_args.data());
			perror("execv"); // Si on est ici, c'est un échec
			_exit(127); 
		}

		// --- PARENT ---
		close(pipefd[1]);

		char buffer[128];
		ssize_t n;
		while((n = read(pipefd[0], buffer, sizeof buffer)) > 0) {
			std::cout.write(buffer, n);
		}
		std::cout.flush();

		int wait_status;
		waitpid(pid, &wait_status, 0);
		
		return WIFEXITED(wait_status) ? WEXITSTATUS(wait_status) : 1;
    }

    std::expected<fs::path, std::string> find_in_path(std::string_view command) {

		const char* start = std::getenv("PATH");
		if(!start) return std::unexpected("PATH non défini");
		
		for(const char* current = start; ; current++) {
			if(*current != delimiter && *current != '\0') { continue; }
			if(current != start) {
				fs::path path;
				path.assign(start, current); 
				path /= command;

				std::error_code ec;
				auto status = fs::status(path, ec);
				if(!ec
					&& fs::is_regular_file(status)
					&& (status.permissions() & (fs::perms::owner_exec | fs::perms::group_exec | fs::perms::others_exec)) != fs::perms::none
				) {
					return path;
				}
			}

			if(*current == '\0') break;
			start = current + 1;
		}

		return std::unexpected("Commande non trouvée");
	}
}