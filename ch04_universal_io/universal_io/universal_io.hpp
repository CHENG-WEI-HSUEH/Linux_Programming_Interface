#ifndef UNIVERSAL_IO_HPP_
#define UNIVERSAL_IO_HPP_

#include <cstddef>       // std::size_t
#include <system_error>  // std::error_code

template <typename T>
struct SysResult {
  T value{};
  std::error_code error{};

  explicit operator bool() const noexcept { return !error; }
};

std::error_code MakeErrnoCode(int saved_errno) noexcept;

class UniqueFD {
 public:
  explicit UniqueFD(int fd = -1) noexcept : fd_(fd) {}
  ~UniqueFD() noexcept { reset(); }

  // Non-copyable
  UniqueFD(const UniqueFD&) = delete;
  UniqueFD& operator=(const UniqueFD&) = delete;

  // Movable
  UniqueFD(UniqueFD&& other) noexcept : fd_(other.Release()) {}
  UniqueFD& operator=(UniqueFD&& other) noexcept {
    if (this != &other) {
      reset(other.Release());
    }
    return *this;
  }

  void reset(int new_fd = -1) noexcept;
  int Get() const noexcept { return fd_; }
  explicit operator bool() const noexcept { return fd_ >= 0; }

  int Release() noexcept {
    const int old = fd_;
    fd_ = -1;
    return old;
  }

  // Explicit close that reports kernel flush/disk errors (unlike ~UniqueFD).
  std::error_code Close() noexcept;

 private:
  int fd_{-1};
};

SysResult<UniqueFD> OpenReadOnly(const char* path) noexcept;
SysResult<UniqueFD> OpenWriteTrunc(const char* path,
                                   unsigned int mode = 0644) noexcept;

SysResult<std::size_t> WriteAll(int fd, const char* data,
                                std::size_t size) noexcept;
SysResult<std::size_t> CopyFile(const char* src, const char* dst) noexcept;

#endif  // UNIVERSAL_IO_HPP_