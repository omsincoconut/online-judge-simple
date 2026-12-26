#include <iostream>
#include <string>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

// helpful functions
bool check_file_extension(const std::string&, const std::string&);