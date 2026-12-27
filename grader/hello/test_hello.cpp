#include "compile_cpp.h"
#include "run_executable.h"

int main() {
    compile_cpp("hello.cpp", "hello");
    run_executable("hello", "1.in", "1.out", "1.err");
}