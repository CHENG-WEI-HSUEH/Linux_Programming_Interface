#include "universal_io/universal_io.hpp"

#include <fcntl.h>   // open, O_RDONLY, O_WRONLY, O_CREAT, O_TRUNC
#include <unistd.h>  // read, write, close, sysconf, _SC_PAGESIZE, ssize_t

#include <cerrno>  // errno, EINTR, EBADF, EIO
#include <vector>  // std::vector

namespace {

std::size_t ComputeCopyBufferSize() noexcept {
  errno = 0;
  const long page_size = ::sysconf(_SC_PAGESIZE);
  const std::size_t base =
      (page_size > 0) ? static_cast<std::size_t>(page_size) : 4096U;
  return base * 16U;  // 64 KiB on a standard 4 KiB page system
}

}  // namespace

std::error_code MakeErrnoCode(int saved_errno) noexcept {
  return std::error_code(saved_errno, std::generic_category());
}

void UniqueFD::reset(int new_fd) noexcept {
  if (fd_ >= 0) {
    ::close(fd_);
  }
  fd_ = new_fd;
}

std::error_code UniqueFD::Close() noexcept {
  if (fd_ < 0) {
    return {};
  }
  const int fd_to_close = Release();
  if (::close(fd_to_close) == -1) {
    return MakeErrnoCode(errno);
  }
  return {};
}

SysResult<UniqueFD> OpenReadOnly(const char* path) noexcept {
  const int fd = ::open(path, O_RDONLY);
  if (fd == -1) {
    return {UniqueFD{}, MakeErrnoCode(errno)};
  }
  return {UniqueFD{fd}, {}};
}

SysResult<UniqueFD> OpenWriteTrunc(const char* path,
                                   unsigned int mode) noexcept {
  const int fd = ::open(path, O_WRONLY | O_CREAT | O_TRUNC, mode);
  if (fd == -1) {
    return {UniqueFD{}, MakeErrnoCode(errno)};
  }
  return {UniqueFD{fd}, {}};
}

SysResult<std::size_t> WriteAll(int fd, const char* data,
                                std::size_t size) noexcept {
  if (fd < 0) {
    return {0, MakeErrnoCode(EBADF)};
  }

  std::size_t total_written = 0;
  while (total_written < size) {
    const ssize_t n =
        ::write(fd, data + total_written, size - total_written);
    if (n == -1) {
      const int saved_errno = errno;
      if (saved_errno == EINTR) {
        continue;  // Retry on signal interruption
      }
      return {total_written, MakeErrnoCode(saved_errno)};
    }
    if (n == 0) {
      return {total_written, MakeErrnoCode(EIO)};
    }
    total_written += static_cast<std::size_t>(n);
  }
  return {total_written, {}};
}

SysResult<std::size_t> CopyFile(const char* src_path,
                                const char* dst_path) noexcept {
  SysResult<UniqueFD> src = OpenReadOnly(src_path);
  if (!src) {
    return {0, src.error};
  }

  SysResult<UniqueFD> dst = OpenWriteTrunc(dst_path);
  if (!dst) {
    return {0, dst.error};  // `src` closes automatically via ~UniqueFD
  }

  std::vector<char> buffer(ComputeCopyBufferSize());
  std::size_t total_copied = 0;

  while (true) {
    const ssize_t bytes_read =
        ::read(src.value.Get(), buffer.data(), buffer.size());
    if (bytes_read == -1) {
      const int saved_errno = errno;
      if (saved_errno == EINTR) {
        continue;
      }
      return {total_copied, MakeErrnoCode(saved_errno)};
    }
    if (bytes_read == 0) {
      break;  // End-of-file (EOF)
    }

    const SysResult<std::size_t> write_res =
        WriteAll(dst.value.Get(), buffer.data(),
                 static_cast<std::size_t>(bytes_read));
    total_copied += write_res.value;
    if (!write_res) {
      return {total_copied, write_res.error};
    }
  }

  const std::error_code close_err = dst.value.Close();
  if (close_err) {
    return {total_copied, close_err};
  }

  return {total_copied, {}};
}