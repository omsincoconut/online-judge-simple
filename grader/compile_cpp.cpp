#include "compile_cpp.h"
#include "../common/headers.h"

void compile_cpp(const std::string &filename, const std::string &objectname) {
    if (!check_file_extension(filename, ".cpp")) {
        throw std::invalid_argument("Filename does not end with .cpp");
    }

    pid_t pid = fork();
    if (pid == -1) {
        std::cout << "Fork failed" << std::endl;
    } else if (pid == 0) {
        char command[] = "/usr/bin/g++";
        char flag_O2[] = "-O2";
        char flag_static[] = "-static";
        char flag_o[] = "-o";

        char* argv[] = {
            command,
            flag_O2,
            flag_static,
            flag_o,
            (char*)objectname.c_str(),
            (char*)filename.c_str(),
            nullptr
        };

        execve(command, argv, environ);
    } else {
        waitpid(pid, NULL, 0);
    }
}