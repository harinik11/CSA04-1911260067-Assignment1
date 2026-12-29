## Task 9 - Memory Hierarchy and I/O

| Level | Typical access time | Typical size |
|---|---|---|
| Registers | under 1 ns | under a few KB |
| Cache | 1-40 ns | KB to tens of MB |
| Main memory | about 100 ns | GB |
| SSD | about 100 us | hundreds of GB to TB |
| Hard disk | about 5-10 ms | TB |
| Network storage | ms or more | TB to PB |

| Data | Where | I/O method |
|---|---|---|
| Brake-sensor readings | Registers and RAM; log to flash later | Interrupt |
| Timetable | RAM/cache, permanent copy on replicated SSD | DMA |
| Smart-card transactions | Committed to SSD at once, replicated | Interrupt + DMA |
| CCTV recordings | RAM buffer, then disks; archive to network storage | DMA |

**Programmed I/O:** CPU checks and copies everything. **Interrupt-driven:** device interrupts per unit of data. **DMA:** controller moves a block and interrupts once per block. DMA suits the CCTV recorder.

**Caching:** most timetable look-ups repeat, so a high hit ratio brings the average time close to cache speed.

### Program results
In case A (110.8 ns): cache gives 0.9 ns, memory 9.9 ns, SSD 100 ns. The **SSD contributes most**.

Starting from case A (`hit_ratio.c`):
| Change | Average | Saving |
|---|---|---|
| Cache hit 90% -> 91% | 99.820 ns | 10.980 ns |
| Memory hit 99.0% -> 99.1% | 100.810 ns | 9.990 ns |

Raising the cache hit ratio by 1 point is worth slightly more here. This depends on the starting ratios.

The look-up calculation is O(1) time and space.

### Alternative: interrupt I/O instead of DMA for 2 GB
2 GB = 2^31 bytes, 4 bytes per interrupt, 2 us each.

| Criterion | Interrupt per word | DMA (1 MiB blocks, assumed) |
|---|---|---|
| Interrupts | 536,870,912 | 2,048 |
| CPU time on interrupts | about 1,074 s (17.9 min) | about 4.1 ms |
| Buffer | small device register/FIFO plus RAM buffer | RAM block buffers, e.g. 2 x 1 MiB |
| Time complexity | O(n / 4) interrupts | O(n / B) interrupts |
| Space | O(1) transfer buffer | O(B) |

**Judgement:** use DMA.
