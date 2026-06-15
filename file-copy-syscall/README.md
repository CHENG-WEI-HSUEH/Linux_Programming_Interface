# file-copy-syscall

A C++ program that copies a file using raw POSIX syscalls (`open`, `read`, `write`, `close`), bypassing the C standard library's buffered I/O (`fopen`/`fread`/`fwrite`).

## Files

| File | Description |
|------|-------------|
| `copy.c` | Source code for the file copy utility |
| `src.txt` | Sample source file used for testing |
| `dest.txt` | Output destination file produced by the program |

## How It Works

1. Opens the source file with `O_RDONLY`.
2. Opens the destination file with `O_WRONLY | O_TRUNC` (overwrites if it exists).
3. Reads from source in 1024-byte chunks and writes each chunk to the destination.
4. Closes both file descriptors when done.

## Build

```bash
g++ -std=c++17 -o copy copy.c
```

## Usage

```bash
./copy <source_file> <destination_file>

# Example
./copy src.txt dest.txt
```

## Key Syscalls

| Syscall | Purpose |
|---------|---------|
| `open(path, flags, mode)` | Open a file and return a file descriptor |
| `read(fd, buf, count)` | Read up to `count` bytes from `fd` into `buf` |
| `write(fd, buf, count)` | Write `count` bytes from `buf` to `fd` |
| `close(fd)` | Release a file descriptor |
