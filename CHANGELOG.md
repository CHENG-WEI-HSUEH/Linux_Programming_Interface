## Jan 1, 2027 - Linux Syscalls, User/Kernel Boundary & Error Handling (TLPI Ch. 1-3)
- Implemented `boundary_errors` static library with an exception-free `SysResult<T>` and `std::error_code` wrapper (`MakeErrnoCode`, `OpenReadOnly`, `GetPageSize`)
- Verified user/kernel I/O boundary (`::write`) and `errno` pitfalls (clobbering, stale values on success, and `sysconf` pre-zeroing)
- Added GoogleTest suite (`BoundaryErrors_test`), CTest integration, and `gcovr` coverage support in CMake

## Dec 30, 2026 - Producer & Consumer Design Pattern (Circular Queue)
- Multiple Producer and Multiple Consumer
- Multiple thread, lock, mutex, and condictional variables practice
- GoogleTest & CTest Coverage rate practice

