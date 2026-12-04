#pragma once
#include <cerrno>
#include <cstring>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

inline bool send_all(int fd, const void* data, std::size_t size) {
    const char* p = static_cast<const char*>(data);
    while (size) {
        const ssize_t n = ::send(fd, p, size, 0);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return false;
        p += n; size -= static_cast<std::size_t>(n);
    }
    return true;
}

inline bool receive_exact(int fd, void* data, std::size_t size) {
    char* p = static_cast<char*>(data);
    while (size) {
        const ssize_t n = ::recv(fd, p, size, 0);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return false;
        p += n; size -= static_cast<std::size_t>(n);
    }
    return true;
}

inline bool send_line(int fd, const std::string& line) {
    const std::string wire = line + "\n";
    return send_all(fd, wire.data(), wire.size());
}

inline bool receive_line(int fd, std::string& line) {
    line.clear();
    char ch;
    while (true) {
        const ssize_t n = ::recv(fd, &ch, 1, 0);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return false;
        if (ch == '\n') return true;
        if (ch != '\r') line.push_back(ch);
        if (line.size() > 1024 * 1024) return false;
    }
}

inline bool send_string(int fd, const std::string& value) {
    return send_line(fd, std::to_string(value.size())) && send_all(fd, value.data(), value.size()) && send_line(fd, "");
}

inline bool receive_string(int fd, std::string& value) {
    std::string length_line;
    if (!receive_line(fd, length_line)) return false;
    std::size_t length = 0;
    try { length = static_cast<std::size_t>(std::stoull(length_line)); } catch (...) { return false; }
    if (length > 1024 * 1024) return false;
    value.resize(length);
    if (length && !receive_exact(fd, value.data(), length)) return false;
    return receive_line(fd, length_line) && length_line.empty();
}
