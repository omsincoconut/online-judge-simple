#include "headers.h"

// helpful functions

bool check_file_extension(const std::string &filename, const std::string &extension) {
    if (filename.size() < extension.size()) return false;
    return filename.substr(filename.size() - extension.size(), extension.size()) == extension;
}