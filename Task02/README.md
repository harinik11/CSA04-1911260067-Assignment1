## Task 2 – Type of Operating System for Each Environment

| Environment | Chosen type | Rejected alternative and reason |
|---|---|---|
| Train-control unit | Hard real-time embedded | Desktop or soft real-time: cannot guarantee 5 ms |
| Platform displays | Embedded, soft real-time | Desktop: unnecessary services |
| Ticket kiosks | Hardened embedded | Desktop: large attack surface |
| Staff handhelds | Handheld/mobile | Laptop OS: battery drain |
| Control-room server | Clustered server | Single mainframe: single point of failure, high cost |
| CCTV server | Multiprocessor (SMP) | Single CPU: too slow |
| Inter-line link | Distributed system | One central machine: failure isolates all lines |

### SMP vs AMP for CCTV
In SMP every processor runs the same OS and shares the work, so camera streams spread evenly. In AMP one master assigns the work and can become a bottleneck. **SMP is chosen.**

### Cluster with fail-over
```text
          operators
              |
        [ virtual IP ]
        /            \
 [Server A: active]  [Server B: standby]
        |<-- heartbeat -->|
        +-- replicated database --+
 If A stops responding, B takes over within seconds.
```
A witness vote is needed so both servers never become active together.

### Alternative: one mainframe instead of a cluster
| Criterion | Mainframe | Cluster |
|---|---|---|
| Failure | Service stops if it fails | Fail-over within seconds |
| Cost | Very high | Servers added as needed |
| Availability (illustration, 99% per node) | 99% for one machine | 99.99% for two independent nodes |
| Throughput | Limited by 1/((1−p) + p/N) | Can also add more nodes |
| Recovery time | O(repair time) | O(detection + recovery) |
| Data space | O(n) | O(r·n) for r copies |

Real mainframes are far more reliable than 99%, but remain a single system.

**Judgement:** use a cluster for the control room.
