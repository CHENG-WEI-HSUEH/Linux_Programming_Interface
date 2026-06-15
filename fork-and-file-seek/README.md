# fork-and-file-seek

Two standalone C programs demonstrating process creation with `fork()` and file positioning with `lseek`, `pread`, and `pwrite`.

## Files

| File | Description |
|------|-------------|
| `fork.c` | Parent/child process demo using `fork()` and `wait()` |
| `lseek_example.c` | File seek and positional I/O demo |
| `testfile.txt` | Scratch file created and manipulated by `lseek_example` |

---

## Program 1: `fork.c`

Forks a child process and runs independent counting loops in both parent and child concurrently.

### Build & Run

```bash
gcc -std=c11 -o fork fork.c

# Arguments: <child_sleep_interval> <parent_sleep_interval>  (seconds)
./fork 1 2
```

### How It Works

1. `main()` calls `fork()` immediately, splitting into parent and child.
2. **Child**: counts up to 50, sleeping `child_interval` seconds between increments. It also forks a second time (via `Replicate()`), creating a grandchild that runs the same loop.
3. **Parent**: counts up to 10, sleeping `parent_interval` seconds, then calls `wait(NULL)` to reap the child before exiting.

### Key Syscalls

| Syscall / Function | Purpose |
|--------------------|---------|
| `fork()` | Duplicate the current process |
| `wait(NULL)` | Block the parent until any child exits |
| `sleep(n)` | Pause execution for `n` seconds |
| `atomic_int` | Simple thread-safe (signal-safe) counter |

---

## Program 2: `lseek_example.c`

Creates a test file, then demonstrates three ways to navigate and read/write at arbitrary offsets.

### Build & Run

```bash
gcc -std=c11 -o lseek_example lseek_example.c
./lseek_example
# Output is printed to stdout; testfile.txt is created/modified in-place.
```

### How It Works

| Demo function | What it shows |
|---------------|--------------|
| `DemoLseek()` | Move the file cursor with `SEEK_SET`, `SEEK_CUR`, and `SEEK_END`, then read from the new position |
| `DemoPread()` | Read 5 bytes at offset 7 **without** moving the file cursor (`pread`) |
| `DemoPwrite()` | Write `"LINUX"` at offset 7 **without** moving the file cursor (`pwrite`) |
| `PrintAll()` | Seek back to the start and print the final file contents |

### Key Syscalls

| Syscall | Purpose |
|---------|---------|
| `lseek(fd, offset, whence)` | Reposition the file offset; `whence` is `SEEK_SET`, `SEEK_CUR`, or `SEEK_END` |
| `pread(fd, buf, count, offset)` | Read from a specific offset without changing the file cursor |
| `pwrite(fd, buf, count, offset)` | Write to a specific offset without changing the file cursor |
