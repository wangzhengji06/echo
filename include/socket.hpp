#pragma once

#include "utils.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include <array>
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unistd.h>

// Ready-made. 127.0.0.1: only programs on this computer can connect.
inline sockaddr_in make_local_address(std::uint16_t port) {
  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_port = htons(port); // revert the little endian to big endian
  address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  return address;
}

// Step 1
inline FileDescriptor make_listener([[maybe_unused]] std::uint16_t port) {
  // TODO 1: ::socket(AF_INET, SOCK_STREAM, 0), owned by a FileDescriptor
  FileDescriptor server_socket{socket(AF_INET, SOCK_STREAM, 0)};
  // TODO 2: ::setsockopt with SO_REUSEADDR
  int should_reuse{1};
  // SO_REUSEADDR -> make use able to reuse the address
  setsockopt(server_socket.get(), SOL_SOCKET, SO_REUSEADDR, &should_reuse,
             sizeof should_reuse);
  // TODO 3: ::bind to make_local_address(port)
  const sockaddr_in addr{make_local_address(5555)};
  if (bind(server_socket.get(), (struct sockaddr *)&addr, sizeof addr) == -1) {
    throw std::runtime_error{"bind"};
  }
  // TODO 4: ::listen, then return& the FileDescriptor
  if (listen(server_socket.get(), SOMAXCONN) == -1) {
    throw std::runtime_error{"bind"};
  }
  return server_socket;
}

// Step 2
inline FileDescriptor
accept_client([[maybe_unused]] const FileDescriptor &listener) {
  int client_socket;
  if ((client_socket = accept(listener.get(), nullptr, nullptr)) == -1) {
    throw std::runtime_error{"accept"};
  }
  return FileDescriptor{client_socket};
}

// Step 3. Returns an empty string when the client has closed the connection.
inline std::string receive([[maybe_unused]] const FileDescriptor &socket) {
  std::array<char, 4096> buffer{};
  while (true) {
    const ssize_t count{recv(socket.get(), buffer.data(), 4096, 0)};
    if (count >= 0) {
      return std::string(buffer.data(), static_cast<std::size_t>(count));
    }
    if (errno != EINTR) {
      throw_errno("recv");
    }
  }
}

// Step 3
inline void send_all([[maybe_unused]] const FileDescriptor &socket,
                     [[maybe_unused]] std::string_view data) {
  // TODO: ::send with MSG_NOSIGNAL, in a loop until data is empty
  while (!data.empty()) {
    const ssize_t count{
        ::send(socket.get(), data.data(), data.size(), MSG_NOSIGNAL)};
    if (count == -1) {
      if (errno == EINTR) {
        continue;
      }
      throw_errno("send");
    }
    data.remove_prefix(static_cast<std::size_t>(count));
  }
}

// Step 4
inline void echo([[maybe_unused]] const FileDescriptor &client) {
  // TODO: receive and send back until receive returns an empty string
  std::string message;
  while ((message = receive(client)) != "") {
    send_all(client, message);
  }
}
