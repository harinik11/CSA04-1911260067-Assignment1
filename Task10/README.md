## Task 10 - Measure and Compare

### read() calls for different file and buffer sizes
Expected = ceil(n / b) + 1. Measured values come from `read_counts.txt` (may include loader reads).

| File size n | b = 8 | b = 64 | b = 4096 |
|---|---|---|---|
| 1,024 B: expected | 129 | 17 | 2 |
| 1,024 B: measured | ___ | ___ | ___ |
| 65,536 B: expected | 8193 | 1025 | 17 |
| 65,536 B: measured | ___ | ___ | ___ |

### Time
| Test | real | user | sys |
|---|---|---|---|
| 1,000,000 getpid() | ___ | ___ | ___ |
| 1,000,000 function calls | ___ | ___ | ___ |
| 1,000 fork + wait | ___ | ___ | ___ |

**Expected:** getpid() is much slower than a function call and shows more sys time, because each call enters the kernel. fork costs far more than either per operation.

**What I observed and why it differs:** ___

**Effect on earlier judgements:** ___ (does it support fewer, larger reads; and the cost of crossing into the kernel in Task 3?)

### Alternative: getpid() through the vDSO (hypothetical)
| Criterion | Real system call | vDSO |
|---|---|---|
| Mode switches for c calls | c entries and returns | 0 |
| Time | O(c), larger constant | O(c), close to a function call |
| Space | O(1) | O(1) shared page |

Linux does not provide getpid() in the vDSO. It does provide calls such as clock_gettime() and gettimeofday(), which only read data the kernel publishes. read(), write(), fork() and execve() cannot use it, because they need privileged work or change kernel state.
