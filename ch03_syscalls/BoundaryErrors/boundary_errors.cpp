#include "BoundaryErrors/boundary_errors.hpp"

#include <fcntl.h>   // open, O_RDONLY
#include <unistd.h>  // close, write, sysconf, STDOUT_FILENO, ssize_t

#include <cerrno>        // errno
#include <iostream>      // std::cout, std::cerr, std::flush
#include <system_error>  // std::error_code, std::generic_category, std::errc


std::error_code MakeErrnoCode(int saved_errno) noexcept {
  return std::error_code(saved_errno, std::generic_category());
}

SysResult<int> OpenReadOnly(const char* path) noexcept {

  // File descriptor 
  const int fd = ::open(path, O_RDONLY);


  // On success, open() returns a non-negative integer representing the file descriptor.
  if (fd == -1) {
    // Capture immediately before any other call
    // errno is a thread-local variable, so we can safely capture it here.
    const int saved_errno = errno;  
    
    // Return a SysResult with the error code {saved_errno, std::generic_category() }
    return {-1, MakeErrnoCode(saved_errno)};
  }

  // On success, return a SysResult with the file descriptor and no error.
  return {fd, {}};
}

// GetPageSize() retrieves the system's page size using sysconf(_SC_PAGESIZE).
// Page indicates the size of a memory page, which is a fundamental unit of memory management in operating systems.
SysResult<long> GetPageSize() noexcept {
  // sysconf() can return -1 for an indeterminate limit without setting errno,
  // so this is one of the rare APIs where you clear errno first.
  errno = 0;

  // Call sysconf to get the page size. 
  // Global namespace operator :: is used to ensure that the global sysconf is called.
  const long page_size = ::sysconf(_SC_PAGESIZE);

  // If sysconf returns -1, check errno to determine if it was an error or an indeterminate limit.
  if (page_size == -1) {
    const int saved_errno = errno;
    if (saved_errno != 0) {
      return {-1, MakeErrnoCode(saved_errno)};
    }
    return {-1, {}};  // Indeterminate, not an error
  }
  return {page_size, {}};
}

