#include "headers.h"

class NetworkInterface{
public:
    // Construct from listener (server-side)
    NetworkInterface(int, sockaddr* = nullptr, socklen_t* = nullptr);

    // Construct from server address (client-side)
    NetworkInterface(sockaddr*, socklen_t = INET_ADDRSTRLEN);

    std::pair<std::vector<std::vector<std::byte>>, int> read_msgs();
    std::pair<ssize_t, int> write_msg(std::span<std::byte> msg);
    int get_fd() const;

    NetworkInterface();
    ~NetworkInterface();
    NetworkInterface& operator=(NetworkInterface &&) noexcept;
    NetworkInterface(NetworkInterface &&x) noexcept;
    NetworkInterface& operator=(const NetworkInterface &) = delete;
    NetworkInterface(const NetworkInterface &x) = delete;

private:
    bool process_byte(std::byte c);
    std::pair<ssize_t, int> write_msg_raw(std::span<std::byte> msg);
    static constexpr int BUFFER_SIZE = 1024;
    
    std::byte read_buf[BUFFER_SIZE];
    std::vector<std::byte> pending_message;
    int fd;
    std::uint16_t remaining_read;
    std::uint8_t reader_state;
};