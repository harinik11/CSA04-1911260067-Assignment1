## Task 8 - CPU States and Protection

- **Mode bit:** shows user mode or kernel mode. Privileged instructions (disable interrupts, halt, change memory maps, direct I/O) run only in kernel mode; otherwise the CPU traps.
- **Interrupt:** asynchronous signal from hardware, such as the hazard sensor.
- **Trap:** caused by the running instruction, such as a system call or fault.
- **Timer interrupt:** returns control to the kernel so no program can keep the CPU forever.

**If any program could disable interrupts or halt the CPU:** the hazard interrupt or timer could be missed and the brake command delayed or never sent.

**Memory protection:** with base and limit registers, each address must satisfy base <= address < base + limit. With paging, each process has page tables with permission bits. A violation traps to the kernel.

### Alternative: polling every 5 ms
| Criterion | Interrupt | Polling every T = 5 ms |
|---|---|---|
| Worst-case notice delay | about 20 us | about T = 5 ms, plus handling |
| Checks per second | Only on events | 200 |
| CPU cost | O(h) for h hazards | O(t / T) over time t |
| Space | O(1) | O(1) |

```text
loop:                         on hazard_interrupt:
    if sensor(): brake()          brake()
    sleep(5 ms)
```
Polling at 5 ms uses the whole 5 ms budget just to notice the hazard, so the deadline can be missed. It also wakes the CPU when nothing happens, wasting power.
**Judgement:** use a high-priority interrupt, with a hardware watchdog.
