## Task 11 - Recommended Operating-System Plan

| Environment | Type and structure | Services and protection | I/O |
|---|---|---|---|
| Train control | Certified hard real-time, microkernel | Minimal; memory isolation, secure boot, watchdog | Interrupt |
| Displays | Embedded Linux, modular | Display and network only; signed updates | Interrupt, DMA |
| Kiosks | Hardened embedded Linux | Process isolation, encryption | Interrupt, DMA |
| Handhelds | Android, managed | Encryption, remote wipe, power saving | Interrupt, DMA |
| Control room | Linux server cluster | Full services, audit, access control | DMA |
| CCTV | Linux SMP | Scheduling, file system, access control | DMA |
| Inter-line link | Redundant Linux gateways | Firewall, authentication, encryption | DMA |

### Evidence
- The 5 ms deadline rejects a general desktop OS (Task 1) and 5 ms polling (Task 8).
- DMA avoids about 537 million interrupts per 2 GB (Task 9).
- Buffer size changes the number of system calls (Task 5).
- My measured system call and fork costs: ___ (from Task 10).

### Limitations and risks
- The 5 ms guarantee must be proved by worst-case timing tests on the real hardware; my Linux tests do not prove it.
- Several platforms need more skills and patching work.
- Cluster faults or a shared software bug can affect both nodes.

### Five-line city network
The plan remains suitable with changes: one cluster per line or zone, a second control site, replicated passenger records with clear ownership, central device management and more CCTV nodes near the cameras. A single shared record server would be a bottleneck and single point of failure.

### Alternative: one RTOS family on all embedded devices
| Criterion | Mixed plan | One RTOS family |
|---|---|---|
| Administration for d devices and f platforms | O(d) rollout, O(f) images to test | O(d) rollout, fewer images |
| Smallest device memory | O(K + S_needed) | Can be equally small if configured |
| One faulty update | Limited to one platform group | Could affect trains, displays and kiosks |

For 130 trains, rollout is still 130 updates; staged releases and rollback are needed in both.
**Judgement:** keep the mixed plan, sharing tools where possible.
