#include "utils.h"

bool check_file_extension(const std::string &filename, const std::string &extension) {
    if (filename.size() < extension.size()) return false;
    return filename.substr(filename.size() - extension.size(), extension.size()) == extension;
}

in_port_t get_port(const std::string &server_ip_str) {
    uint32_t start_pos = std::find(server_ip_str.begin(), server_ip_str.end(), ':') - server_ip_str.begin() + 1;
    return htons(atoi(server_ip_str.substr(start_pos, server_ip_str.size() - start_pos).c_str()));
}

in_port_t get_port(const sockaddr_in &addr) {
    return addr.sin_port;
}

void get_addr(const std::string &server_ip_str, in_addr &addr) {
    uint32_t end_pos = std::find(server_ip_str.begin(), server_ip_str.end(), ':') - server_ip_str.begin();
    inet_pton(AF_INET, server_ip_str.substr(0, end_pos).c_str(), &addr);
}

std::string get_ipstr(const sockaddr_in &addr) {
    char buf[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &addr.sin_addr, buf, sizeof(buf));
    return std::string(buf);
}