## Task 3 - Operating-System Structures

| Structure | Reliability | Performance | Ease of updating |
|---|---|---|---|
| Simple / monolithic | Low: one driver fault can crash all | High: direct calls | Hard if built as one image |
| Layered | Easier to test layer by layer | Lower: calls cross layers | Good if interfaces stay fixed |
| Microkernel | High: drivers run as separate processes | Message-passing overhead | Restart or replace one server |
| Modular (LKM) | Module still runs in kernel mode | High | Load or unload at run time |
| Hybrid | Medium | High | Medium |

### Real systems
- **Linux:** monolithic kernel with loadable modules.
- **Windows:** hybrid.
- **Android:** modified Linux kernel with hardware abstraction, runtime and framework layers above it.
- **QNX:** microkernel. **FreeRTOS:** small real-time kernel; tasks usually share one address space.

### Choices
- **Train-control unit: microkernel RTOS (QNX class).** A failed driver is isolated from the brake task, and the trusted kernel is small. Layered is rejected for extra delay, monolithic for poor fault isolation.
- **Control-room server: modular monolithic (Linux).** It needs throughput, wide driver support and patching. A microkernel gives less benefit here because the cluster already covers failures.

### Alternative: monolithic kernel on the train unit
| Criterion | Microkernel | Monolithic |
|---|---|---|
| Service request | Message to server and reply: more switches, O(1) each plus O(m) copy for m bytes | One system call: O(1) |
| Kernel memory | Small | Larger: O(K + all drivers) |
| Faulty driver | That server restarts | Whole kernel may crash |

```text
microkernel:  app -> kernel -> driver server -> kernel -> app
monolithic:   app -> kernel (driver inside) -> app
```
**Judgement:** monolithic is faster per request, but isolation and a tested deadline matter more for braking.
