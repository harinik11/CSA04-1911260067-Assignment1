## Task 1 – Requirements of Each Computing Environment

Ranking rule: safety first, then train service, then money and personal data, then convenience.

| Environment | Rank 1 | Rank 2 | Rank 3 | Lower ranks | Justification |
|---|---|---|---|---|---|
| Train-control unit | Brake within 5 ms | Reliability | Security | Throughput, power | A late brake can cost lives |
| Platform displays | Reliability | Security | Response (1–2 s) | Throughput, power | Wrong messages can cause panic |
| Ticket kiosks | Security | Reliable payment | Touch response | Throughput, power | Card data is at risk |
| Staff handhelds | 10-hour battery | Communication | Security | Response, throughput | A dead device cuts off staff |
| Control-room server | Availability | Data integrity and security | Response | Throughput, power | It tracks every train |
| CCTV server | Throughput | Alert response | Reliability | Security, power | Must keep up with 600–2,400 cameras |
| Inter-line link | Security | Reliability | Response | Throughput, power | Main entry point for attackers |

### Conflicts
| Conflict | Resolution |
|---|---|
| Fixed response time vs background services | Dedicated real-time OS |
| Never stop vs security updates | Cluster with rolling updates |
| Battery life vs constant tracking | Sleep states and push messages |
| Security checks vs response time | Lightweight message authentication |

**Safety-critical:** the 5 ms brake deadline and train-unit reliability; also train positions and emergency messages.

### Lessons from OS history
| Stage | Application |
|---|---|
| Batch | Nightly fare reports |
| Multiprogramming | CCTV processing |
| Time-sharing | Control-room operators |
| Personal computers | Operator consoles, not brakes |
| Mobile | Staff handhelds |
| Distributed | Server cluster and inter-line link |

### Alternative: one general-purpose OS on every device
| Criterion | One OS | Different OS per environment |
|---|---|---|
| Worst-case brake response | Unbounded | Bounded and tested |
| Memory per device | Several GB | KB–MB on small units |
| Administration | One platform, large patches | 3–4 platforms, smaller patches |
| Scheduling time | O(log n), no deadline guarantee | O(1) fixed priority |
| Space for D devices | O(D × (K + S_all)) | O(D × (K + S_needed)) |

K = kernel size, S = service size.

**Judgement:** reject the single desktop OS, because it cannot guarantee the 5 ms brake deadline.
