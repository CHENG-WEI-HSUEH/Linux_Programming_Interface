#ifndef _BOUNDARY_ERRORS_HPP_
#define _BOUNDARY_ERRORS_HPP_

#include <system_error>

// Minimal exception-free result wrapper (zero heap allocation).
template <typename T>
struct SysResult {
  T value{};
  std::error_code error{};

  explicit operator bool() const noexcept { return !error; }
};

// Receives an errno value and returns a std::error_code with the generic_category.
// Generic category
// https://en.cppreference.com/w/cpp/error/generic_category
std::error_code MakeErrnoCode(int saved_errno) noexcept;
// Opens a file in read-only mode and returns a SysResult containing the file descriptor or an error code.
SysResult<int> OpenReadOnly(const char* path) noexcept;
SysResult<long> GetPageSize() noexcept;


#endif  // _BOUNDARY_ERRORS_HPP_