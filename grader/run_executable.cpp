#include "run_executable.h"
#include "../common/headers.h"

void run_executable(const std::string &executable_name,
        const std::string &input_filename,
        const std::string &output_filename,
        const std::string &err_filename) {    
    pid_t pid = fork();
    if (pid == 0) {
        int input_fd = open(input_filename.c_str(), O_RDONLY);
        int output_fd = open(output_filename.c_str(), O_WRONLY|O_CREAT, O_CREAT);
        int err_fd = open(err_filename.c_str(), O_WRONLY|O_CREAT, O_CREAT);

        dup2(input_fd, STDIN_FILENO);
        dup2(output_fd, STDOUT_FILENO);
        dup2(err_fd, STDERR_FILENO);

        close(input_fd);
        close(output_fd);
        close(err_fd);

        char *argv[] = {
            (char*)executable_name.c_str(),
            nullptr
        };
        execve((char*)executable_name.c_str(), argv, environ);
    } else {
        waitpid(pid, NULL, 0);
    }
}