## Task 5 - System Calls

### Categories
| Category | Examples |
|---|---|
| Process control | fork, execve, exit, wait4 |
| File management | openat, read, write, close |
| Device management | ioctl, read, write |
| Information maintenance | getpid, clock_gettime |
| Communication | pipe, socket, send |
| Protection | chmod, chown, umask |

### What happens on read(fd, buf, n)
1. The program calls the C library wrapper `read()`.
2. The wrapper puts the call number and arguments in registers.
3. A trap instruction (`syscall` on x86-64) is executed.
4. The CPU switches from user mode to kernel mode.
5. The kernel finds the handler in the system call table and checks fd and buffer.
6. It copies data from the page cache or device to the user buffer, blocking if needed.
7. The return value goes in a register and the CPU returns to user mode.
8. The wrapper returns the byte count, or -1 and sets errno.

**Parameter passing:** registers (used by x86-64 Linux, up to 6 arguments); a memory block whose address is in a register; or the stack.

**strace** shows each system call with its arguments and return value. `-c` gives counts and time.

### Buffer size (69-byte file, including the final read that returns 0)
| Buffer | read() calls |
|---|---|
| 8 | 10 |
| 64 | 3 |
| 4096 | 2 |

Calls = ceil(n / b) + 1. strace may show additional read() calls made while the program loads the C library. See the strace output files.

### Alternative: fopen and fgets (`task05_stdio.c`)
| | read() with b-byte buffer | fopen/fgets |
|---|---|---|
| System calls | ceil(n/b) + 1 | about ceil(n/B) + 1, B = library buffer (often 4096) |
| Time | O(n) work + O(n/b) calls | O(n) work + O(n/B) calls |
| Extra space | O(b) | O(B) library buffer + O(line buffer) |

Library buffering helps when the program's own buffer is small, at the cost of one extra copy.

### Comparing strace with the program's count
The program counts only the read() calls inside `count_file()`. `strace` traces the whole process, so it also shows the read() the dynamic loader makes while loading the C library. The total in `strace -c` is therefore higher than the program's count (normally by 1). In `strace -e trace=read,write,openat`, the program's own calls are the ones that follow the `openat` of `events.log` for reading.

Evidence: `output.txt`, `strace_count.txt`, `strace_trace.txt`, `strace_buf8.txt`, `strace_buf4096.txt`, `strace_stdio.txt`.
