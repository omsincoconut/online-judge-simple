#include "../common/common.h"

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "File missing\n";
        return 0;
    }

    const std::string server_ip_str = "127.0.0.1:8080";

    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    get_addr(server_ip_str, server_addr.sin_addr);
    server_addr.sin_port = get_port(server_ip_str);
    NetworkInterface server((sockaddr*)&server_addr);

    std::string filename(argv[1]);
    std::ifstream inf(filename);
    std::vector<std::byte> to_send;

    std::cout << "Sending" << std::endl;
    for (char c; (inf.get(c), inf.eof()) == false; ) {
        to_send.emplace_back((std::byte)c);
    }
    server.write_msg(to_send);
    std::cout << "Sent" << std::endl;
}