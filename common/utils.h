#include "headers.h"

bool check_file_extension(const std::string&, const std::string&);

in_port_t get_port(const std::string&);
in_port_t get_port(const sockaddr_in&);

void get_addr(const std::string&, in_addr&);

std::string get_ipstr(const sockaddr_in&);