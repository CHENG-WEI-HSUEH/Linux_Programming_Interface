#include "../BoundaryErrors/boundary_errors.hpp"

#include <iostream>
#include <fcntl.h>   // open, O_RDONLY
#include <unistd.h>  // close, write, sysconf, STDOUT_FILENO, ssize_t
#include <cerrno>        // errno

#include <gtest/gtest.h> // Google Test framework
#include <system_error>  // std::error_code, std::generic_category, std::



TEST(BoundaryErrorsTEST, UserKernelBoundary) {

  // Direct syscall wrapper immediately crosses into the kernel.
  constexpr char kMsg[] = "[sys]  direct ::write() crossed into the kernel NOW\n";
  const ssize_t n = ::write(STDOUT_FILENO, kMsg, sizeof(kMsg) - 1);
  EXPECT_EQ(n, sizeof(kMsg) - 1);
  ASSERT_NE(n, -1) << "write failed: " << MakeErrnoCode(errno).message();

}

TEST(BoundaryErrorsTEST, ErrnoClobber) {
  
  const char* missing = "/tmp/tlpi_does_not_exist_12345";
  EXPECT_EQ(::open(missing, O_RDONLY), -1);

  // WRONG: cleanup runs before saving errno, overwriting ENOENT with EBADF.
  const int fd = ::open(missing, O_RDONLY);
  EXPECT_EQ(fd, -1);

  if (fd == -1) {
    const int cleanup_rc = ::close(-1);  // Simulates unrelated cleanup syscall
    
    EXPECT_EQ(cleanup_rc, -1);
    
    (void)cleanup_rc;
    const int clobbered_errno = errno;

    EXPECT_EQ(clobbered_errno, EBADF);
    std::cout << "WRONG (read after close): errno=" << clobbered_errno << " ("
              << MakeErrnoCode(clobbered_errno).message() << ")\n";
  }

  // RIGHT: OpenReadOnly() saved errno before returning.
  const SysResult<int> res = OpenReadOnly(missing);
  EXPECT_FALSE(res);


  std::cout << "RIGHT (saved early):      errno=" << res.error.value()
            << " (" << res.error.message() << ")\n";


  if (res.error == std::errc::no_such_file_or_directory) {
    std::cout << "  -> Matched std::errc::no_such_file_or_directory\n";
  }

}

TEST(BoundaryErrorsTEST, StaleErrno) {
  const char* missing = "/tmp/tlpi_does_not_exist_12345";
  const int fd = ::open(missing, O_RDONLY);

  EXPECT_EQ(fd, -1);
  std::cout << "After failing open(): errno=" << errno << '\n';


  const int ok_fd = ::open("/dev/null", O_RDONLY);
  EXPECT_NE(ok_fd, -1);

  // Syscall wrappers generally leave errno untouched on success.
  std::cout << "After succeeding open(\"/dev/null\"): fd=" << ok_fd
            << ", yet stale errno=" << errno << '\n';
  ::close(ok_fd);
  
}