## Task 6 - Process Control System Calls

- **fork():** creates a child copy of the process.
- **exec():** replaces the process image with a new program.
- **wait()/waitpid():** parent waits and collects the child's status.
- **exit():** ends the process and leaves a status.

A shell forks, the child execs the command, and the shell waits and reads the status with WIFEXITED/WEXITSTATUS or WIFSIGNALED/WTERMSIG.

**Why fork + exec:** between the two, the child can redirect files, set up pipes or drop privileges without changing the shell.

**fflush before fork:** unflushed output in the stdio buffer is copied into the child and could be printed twice.

**Zombie:** a finished child not yet waited for. It holds a process-table entry (PID and exit status), not its memory. The parent removes it with wait. If the parent exits, init or a subreaper adopts and reaps it.

**Orphan:** a running child whose parent has exited. It is adopted by init or a subreaper.

### Process diagrams
```text
A: parent --fork--> child --exec true--------> exit 0 --> waitpid: exited 0
B: parent --fork--> child --exec sh "exit 7"-> exit 7 --> waitpid: exited 7
C: parent --fork--> child --raise(SIGKILL)---> killed --> waitpid: signal 9
```

### Alternative: posix_spawn (`task06_spawn.c`) or threads
| Criterion | fork + exec | posix_spawn | Threads |
|---|---|---|---|
| Time for c commands | O(c x (P + L)) | O(c x L), can avoid copying page tables | O(c), no new program loaded |
| Memory | Copy-on-write; page tables O(P) | Usually shares until exec | Shares whole address space |
| Isolation | Separate process | Separate process | Weak: one fault can end all |

P = parent pages, L = cost of loading the program. Threads cannot directly run a separate program.
**Judgement:** processes for operator commands; posix_spawn suits a large parent that only starts programs.

### Measured time for 1,000 commands
`collect.sh` runs `task06_forkexec.c` and `task06_spawn.c` and writes the times to `timing.txt`. Zombie evidence is in `zombies.txt` (state `Z`).

| Method | real | user | sys |
|---|---|---|---|
| fork + exec | ___ | ___ | ___ |
| posix_spawn | ___ | ___ | ___ |
