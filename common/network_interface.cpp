#include "network_interface.h"

// Construct from listener (server-side)
NetworkInterface::NetworkInterface(int listener_fd, sockaddr *addr, socklen_t *addr_len) {
    fd = accept(listener_fd, addr, addr_len);
}

// Construct from server address (client-side)
NetworkInterface::NetworkInterface(sockaddr* addr, socklen_t addr_len) {
    fd = socket(AF_INET, SOCK_STREAM, 0);
    connect(fd, addr, addr_len);
}

std::pair<std::vector<std::vector<std::byte>>, int> NetworkInterface::read_msgs() {
    std::vector<std::vector<std::byte>> result;

    ssize_t read_result;
    while (true) {
        read_result = read(fd, read_buf, BUFFER_SIZE);

        if (read_result > 0 || (read_result == -1 && errno == EINTR)) {
            for (int i = 0; i < read_result; i++) {
                if (process_byte(read_buf[i])) {
                    result.push_back(pending_message);
                }
            }
            continue;
        }

        return {result, read_result == -1 ? errno : 0};
    }
}

std::pair<ssize_t, int> NetworkInterface::write_msg(std::span<std::byte> msg) {
    if (msg.size() >= (1<<16)) throw std::invalid_argument("msg too long");

    std::vector<std::byte> length_header = {(std::byte)(msg.size()>>8), (std::byte)(msg.size()&255)};
    write_msg_raw(length_header);
    return write_msg_raw(msg);
}

int NetworkInterface::get_fd() const {
    return fd;
}

// Special functions
NetworkInterface::NetworkInterface() {
    fd = -1;
}

NetworkInterface::~NetworkInterface() {
    if (fd != -1) close(fd);
}

NetworkInterface& NetworkInterface::operator=(NetworkInterface &&x) noexcept {
    if (this == &x) return *this;
    if (this-> fd != -1) close(this->fd);

    memcpy(this->read_buf, x.read_buf, sizeof(this->read_buf));
    this->pending_message = std::move(x.pending_message);
    this->fd = x.fd;
    this->remaining_read = x.remaining_read;
    this->reader_state = x.reader_state;

    x = NetworkInterface();

    return *this;
}

NetworkInterface::NetworkInterface(NetworkInterface &&x) noexcept {
    *this = std::move(x);
}

bool NetworkInterface::process_byte(std::byte c) {
    switch (reader_state) {
        case 0:
            pending_message.clear();
            remaining_read = (std::uint16_t)c;
            reader_state = 1;
            return false;

        case 1:
            remaining_read = (remaining_read<<8)|(std::uint16_t)c;
            if (remaining_read == 0) {
                reader_state = 0;
                return true;
            } else {
                reader_state = 2;
                return false;
            }
            
        case 2:
            pending_message.push_back(c);
            remaining_read--;
            if (remaining_read == 0) {
                reader_state = 0;
                return true;
            } else {
                return false;
            }
            
        default:
            throw std::runtime_error("Invalid reader_state");
    }
}

std::pair<ssize_t, int> NetworkInterface::write_msg_raw(std::span<std::byte> msg) {
    ssize_t result = 0;
    ssize_t write_result;

    while (result < msg.size()) {
        write_result = write(fd, &msg[result], (ssize_t)msg.size() - result);

        if (write_result >= 0) {
            result += write_result;
            continue;
        }

        if (errno == EINTR) continue;

        return {result, errno};
    }
    return {result, 0};
}