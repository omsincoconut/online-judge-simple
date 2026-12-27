#include "../common/common.h"
#include "compile_cpp.h"
#include "run_executable.h"

int make_listener() {
    constexpr uint16_t PORT = 8080;

    int listener_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    sockaddr_in self_address{};
    self_address.sin_family = AF_INET;
    self_address.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &self_address.sin_addr);

    bind(listener_fd, (sockaddr*)&self_address, sizeof(self_address));
    listen(listener_fd, 1024);

    return listener_fd;
}

int main() {
    int listener_fd = make_listener();
    NetworkInterface client(listener_fd);
    std::cout << "Client connected" << std::endl;

    std::vector<std::byte> code_byte;
    while (code_byte.empty()) {
        std::vector<std::vector<std::byte>> tmp = get<0>(client.read_msgs());
        if (tmp.size() > 0) code_byte = tmp[0];
    }
    std::cout << "Code received" << std::endl;
    std::ofstream ouf("test1/test1.cpp");
    for (std::byte c : code_byte) {
        std::cout << (char)c;
        ouf << (char)c;
    }
}