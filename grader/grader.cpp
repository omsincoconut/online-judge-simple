#include "compile_cpp.h"
#include "run_executable.h"

int main() {
    compile_cpp("hello/hello.cpp", "hello/hello");
    run_executable("hello/hello", "hello/1.in", "hello/1.out", "hello/1.err");
}