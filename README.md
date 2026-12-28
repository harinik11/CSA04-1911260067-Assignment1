# CSA0419 - Operating Systems: Assignment 1 (CO1)

Title: Evaluate and Justify the Operating-System Design of a Smart Metro Rail Network

## Student Details
- Name: Harini K
- Register Number: 1911260067
- Course: CSA0419 - Operating Systems (Slot B)
- Faculty: Dr. Krishnaraj Mony
- Institution: SIMATS Engineering, Saveetha Institute of Medical and Technical Sciences
- GitHub Repository: https://github.com/harinik11/CSA04-1911260067-Assignment1

## Environment & Compilation
- OS / Distribution: Ubuntu (WSL2 on Windows)
- Compiler: gcc-14 (Ubuntu 14.3.0-14ubuntu1.1) 14.3.0
- Tools: strace 6.19, git 2.53.0
- Standard Compile Command: gcc-14 -std=c11 -Wall -Wextra <source.c> -o <output>

## Summary of Task Results
- Task 01: Ranked requirements across all 7 Smart Metro Rail Network environments.
- Task 02: Evaluated and selected OS types with rejected alternatives.
- Task 03: Compared OS structures for train control and control room.
- Task 04: Justified OS service inclusions/exclusions and payment isolation.
- Task 05: Implemented count_file() using read(), verified lines 5, bytes 69, read() calls 3, and compared 8, 64, and 4096-byte buffers via strace.
- Task 06: Completed waitpid() status macros (job A: 0, job B: 7, job C: signal 9) and verified zombie creation via ps.
- Task 07: Documented system programs, policy vs mechanism, and Linux boot sequence outputs.
- Task 08: Analyzed CPU modes, interrupts, traps, and memory protection vs polling.
- Task 09: Completed avg_access() and verified Cases A (110.800 ns), B (4.978 ns), and C (2.090 ns).
- Task 10: Benchmarked strace syscall counts, 1,000,000 getpid() vs function calls, and 1,000 fork() + waitpid() calls.
- Task 11: Consolidated the final OS architecture plan and 5-line scalability defense.
- Task 12: Re-evaluated and adapted the design for driverless trains and cloud-hosted mobile ticketing.
