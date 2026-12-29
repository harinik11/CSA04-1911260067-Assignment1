## Task 7 - System Programs, Design and Implementation

| System program category | Example |
|---|---|
| File management | cp, mv, rm |
| Status information | ps, top, df |
| File modification | nano, sed |
| Programming-language support | gcc, python |
| Program loading | ld, ld.so |
| Communications | ssh, scp |
| Background services | cron, sshd, systemd units |

**Policy vs mechanism:** mechanism is how, policy is what.
- Scheduling: the timer interrupt and context switch are mechanisms; "brake task has highest priority" is policy.
- Protection: page tables are the mechanism; "kiosk UI cannot read payment memory" is policy.

**Language**
- Train-control OS: C with a little assembly, under strict coding rules and certification. Rust is promising for memory safety, but certified tools and suppliers must be checked.
- Control-room OS: Linux, mainly C with some assembly and Rust; applications may use C++ or Rust.

### Boot sequence
```text
Power on -> Firmware (BIOS/UEFI) -> Boot loader (GRUB)
         -> Kernel + initramfs -> First process (systemd, PID 1) -> Services
```
**On my machine (WSL2):** dmesg shows Linux 6.18.58.1 (WSL2) running on Microsoft Hyper-V. The command line shows `initrd=\initrd.img`; WSL starts the kernel inside a lightweight virtual machine, so there is no usual GRUB stage. systemd-analyze reports 1.816 s of userspace start-up.

A **loadable kernel module** is inserted with `modprobe`; its init function registers a driver or feature in the running kernel without a reboot. It runs in kernel mode, so a faulty module can crash the system.

### Alternative: train kernel entirely in assembly
| Criterion | C (+ little assembly) | All assembly |
|---|---|---|
| Speed | Near optimal; same Big-O | Small constant gains possible |
| Code size | Compact | Can be smaller, but much more source |
| Porting | Recompile and rewrite small hardware part, O(h) | Rewrite everything, O(N) |
| Finding faults | Easier review and testing | Much harder |

h = hardware-specific code, N = whole kernel.
**Judgement:** use C, with assembly only for start-up and context switching.
