# Linux System Programming Examples

A collection of hands-on C/C++ programs exploring core Linux system programming concepts, including POSIX file I/O and process management.

## Repository Structure

```
linux/
├── file-copy-syscall/    # Low-level file copying via POSIX open/read/write
├── fork-and-file-seek/   # Process creation with fork() and file positioning with lseek
└── daemon_keylogger/     # Keyboard event daemon using /dev/input and systemd
```

## Subfolders

### [`file-copy-syscall/`](./file-copy-syscall/)

Demonstrates copying a file using raw POSIX syscalls (`open`, `read`, `write`, `close`) without any C standard library buffering. Written in C++.

### [`fork-and-file-seek/`](./fork-and-file-seek/)

Two programs covering process management and advanced file I/O:

- **`fork.c`** — Spawns child processes using `fork()` and coordinates parent/child execution with `wait()`.
- **`lseek_example.c`** — Shows how to navigate a file with `lseek` (`SEEK_SET`, `SEEK_CUR`, `SEEK_END`) and perform positional reads/writes with `pread`/`pwrite`.

### [`daemon_keylogger/`](./daemon_keylogger/)

A Linux daemon that captures raw keyboard events via the kernel input subsystem (`/dev/input/eventX`) and logs keycodes to a file. Deployed as a `systemd` service running as root. Covers `struct input_event`, `EV_KEY` event handling, and systemd unit files.

## Prerequisites

- GCC / G++ with C11 or C++17 support
- A POSIX-compatible Linux environment

## Building

Each subfolder contains a standalone source file. Compile with:

```bash
# file-copy-syscall
g++ -std=c++17 -o copy file-copy-syscall/copy.c

# fork-and-file-seek
gcc -std=c11 -o fork    fork-and-file-seek/fork.c
gcc -std=c11 -o lseek_example fork-and-file-seek/lseek_example.c
```
