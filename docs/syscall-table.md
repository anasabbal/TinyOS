<!-- Syscall ABI contract: specify register convention, numbers, arguments, errors, structures and validation rules shared by kernel and libc. Never silently reuse shipped numbers. -->

# Syscall Table

This document defines the system call interface between user programs and the TinyOS kernel. The user-side wrappers live in `libc/`, the kernel side in `kernel/syscall/`. Both must match this file.

---

## 1. Calling convention

The `syscall` instruction (x86_64), following the Linux register convention for familiarity.

| Register | Use |
|---|---|
| `rax` | Syscall number (in), return value (out) |
| `rdi` | Argument 1 |
| `rsi` | Argument 2 |
| `rdx` | Argument 3 |
| `r10` | Argument 4 (not `rcx`, which `syscall` overwrites) |
| `r8` | Argument 5 |
| `r9` | Argument 6 |
| `rcx` | Destroyed (holds return RIP) |
| `r11` | Destroyed (holds saved RFLAGS) |

All other registers are preserved.

### Return values
- Success: zero or a positive value.
- Failure: a **negative error code** (`-ENOENT`, etc.). The libc wrapper converts it to `-1` and sets `errno`.

### CPU setup (MSRs)
- `EFER.SCE` = 1 enables `syscall`/`sysret`.
- `STAR` holds kernel and user segment bases.
- `LSTAR` holds the entry point address.
- `SFMASK` masks `RFLAGS` bits on entry (clear `IF` so entry is not interrupted before the stack switch).

### GDT order required by `STAR`
| Selector | Entry |
|---|---|
| `0x08` | Kernel code |
| `0x10` | Kernel data |
| `0x18` | User data |
| `0x20` | User code |

---

## 2. Rules for every syscall handler

1. Validate every user pointer before use. The range must be in the user half and mapped.
2. Copy data with `copy_from_user()` / `copy_to_user()`, never dereference user pointers directly.
3. Validate file descriptors, sizes and flags. Reject unknown flag bits with `-EINVAL`.
4. Bound string lengths (maximum path length 4096 bytes).
5. Never trust a length that would overflow when added to a pointer.
6. Return an error code, never panic because of bad user input.
7. If a handler blocks, the task goes to a wait queue and the scheduler runs another task.

---

## 3. Error codes

| Name | Value | Meaning |
|---|---|---|
| `EPERM` | 1 | Operation not permitted |
| `ENOENT` | 2 | No such file or directory |
| `ESRCH` | 3 | No such process |
| `EINTR` | 4 | Interrupted |
| `EIO` | 5 | I/O error |
| `E2BIG` | 7 | Argument list too long |
| `ENOEXEC` | 8 | Not an executable (bad ELF) |
| `EBADF` | 9 | Bad file descriptor |
| `ECHILD` | 10 | No child processes |
| `EAGAIN` | 11 | Try again |
| `ENOMEM` | 12 | Out of memory |
| `EACCES` | 13 | Permission denied |
| `EFAULT` | 14 | Bad user address |
| `EEXIST` | 17 | File exists |
| `ENOTDIR` | 20 | Not a directory |
| `EISDIR` | 21 | Is a directory |
| `EINVAL` | 22 | Invalid argument |
| `EMFILE` | 24 | Too many open files |
| `ENOSPC` | 28 | No space left on device |
| `ESPIPE` | 29 | Illegal seek |
| `EPIPE` | 32 | Broken pipe |
| `ENOSYS` | 38 | Syscall not implemented |

---

## 4. Syscall list

### 4.1 Phase 1: minimum (Milestone M7)

| No | Name | Arguments | Returns | Description |
|---|---|---|---|---|
| 0 | `read` | `int fd, void *buf, size_t len` | bytes read, 0 at EOF | Read from a file or device |
| 1 | `write` | `int fd, const void *buf, size_t len` | bytes written | Write to a file or device |
| 4 | `exit` | `int code` | does not return | Terminate the calling process |
| 5 | `getpid` | none | process id | Get current process id |

### 4.2 Phase 2: files and programs (M8 to M10)

| No | Name | Arguments | Returns | Description |
|---|---|---|---|---|
| 2 | `open` | `const char *path, int flags` | fd | Open a file |
| 3 | `close` | `int fd` | 0 | Close a file descriptor |
| 6 | `fork` | none | child pid in parent, 0 in child | Duplicate the process |
| 7 | `exec` | `const char *path, char *const argv[]` | no return on success | Replace process image |
| 8 | `wait` | `int pid, int *status` | pid of finished child | Wait for a child to exit |
| 9 | `sbrk` | `intptr_t increment` | previous break | Grow or shrink user heap |
| 11 | `readdir` | `int fd, struct dirent *entry` | 1 entry, 0 at end | Read directory entries |
| 12 | `stat` | `const char *path, struct stat *st` | 0 | Get file information |
| 15 | `lseek` | `int fd, off_t off, int whence` | new offset | Move file position |
| 16 | `mkdir` | `const char *path` | 0 | Create directory |
| 17 | `unlink` | `const char *path` | 0 | Remove file |
| 18 | `chdir` | `const char *path` | 0 | Change working directory |
| 19 | `getcwd` | `char *buf, size_t size` | length | Get working directory |

### 4.3 Phase 3: IPC and system (M11)

| No | Name | Arguments | Returns | Description |
|---|---|---|---|---|
| 10 | `pipe` | `int fds[2]` | 0 | Create a pipe |
| 13 | `sleep_ms` | `unsigned ms` | 0 | Sleep for a number of milliseconds |
| 14 | `kill` | `int pid, int sig` | 0 | Send a signal |
| 20 | `dup` | `int fd` | new fd | Duplicate a descriptor |
| 21 | `dup2` | `int oldfd, int newfd` | newfd | Duplicate onto a specific descriptor |
| 22 | `uptime_ms` | none | milliseconds | Time since boot |
| 23 | `meminfo` | `struct meminfo *out` | 0 | Memory statistics |
| 24 | `getppid` | none | parent pid | Parent process id |
| 25 | `yield` | none | 0 | Give up the CPU |

Numbers 26 and above are free for future use. Never reuse a number once it has shipped; mark it deprecated instead.

---

## 5. Flags and structures

### `open` flags
| Flag | Value | Meaning |
|---|---|---|
| `O_RDONLY` | 0x0 | Read only |
| `O_WRONLY` | 0x1 | Write only |
| `O_RDWR` | 0x2 | Read and write |
| `O_CREAT` | 0x40 | Create if missing |
| `O_TRUNC` | 0x200 | Truncate to zero length |
| `O_APPEND` | 0x400 | Append on each write |

### `lseek` whence
| Name | Value |
|---|---|
| `SEEK_SET` | 0 |
| `SEEK_CUR` | 1 |
| `SEEK_END` | 2 |

### Standard descriptors
| fd | Name |
|---|---|
| 0 | stdin |
| 1 | stdout |
| 2 | stderr |

### `struct stat` (fields)
- `size` (64-bit)
- `type` (file, directory, device, pipe)
- `mode` (permission bits, simple)
- `inode` number
- `mtime` (optional)

### `struct dirent` (fields)
- `inode` number
- `type`
- `name` (up to 255 characters, null-terminated)

### Signals (basic)
| Name | Number | Default action |
|---|---|---|
| `SIGINT` | 2 | Terminate (sent by Ctrl+C) |
| `SIGKILL` | 9 | Terminate, cannot be caught |
| `SIGTERM` | 15 | Terminate |
| `SIGCHLD` | 17 | Ignore |

---

## 6. Implementation checklist for adding a syscall

1. Choose the number and add it to the table in this file.
2. Add the number to `kernel/include/syscall_numbers.h`.
3. Write the handler in `kernel/syscall/` with argument validation.
4. Register it in the dispatch table.
5. Add the wrapper in `libc/`.
6. Add a user-space test in `tests/`.
7. Document errors it can return.

---

## 7. Test expectations

- Unknown syscall number returns `-ENOSYS`.
- Passing `NULL` or a kernel address as a buffer returns `-EFAULT`, never crashes the kernel.
- `write(1, ...)` outputs to the console.
- `read` on an empty keyboard buffer blocks until input.
- `exit` frees the process memory and makes the parent's `wait` return.