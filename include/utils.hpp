#pragma once

#include <unistd.h>

#include <cerrno>
#include <system_error>
#include <utility>

class FileDescriptor {
public:
  explicit FileDescriptor(int fd) noexcept : m_fd{fd}
  {
  }

  FileDescriptor(FileDescriptor&& other) noexcept
    : m_fd{std::exchange(other.m_fd, -1)}
  {
  }

  FileDescriptor(const FileDescriptor&)            = delete;
  FileDescriptor& operator=(const FileDescriptor&) = delete;

  ~FileDescriptor()
  {
    if (m_fd >= 0) {
      ::close(m_fd);
    }
  }

  [[nodiscard]] int get() const noexcept
  {
    return m_fd;
  }

private:
  int m_fd;
};

[[noreturn]] inline void throw_errno(const char* what)
{
  throw std::system_error{errno, std::generic_category(), what};
}
