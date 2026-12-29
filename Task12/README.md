## Task 12 - Design Challenge: Driverless Trains and Cloud Ticketing

**Decision: MODIFY** the original plan, with a redesign of the on-board computer and passenger-data parts.

### A. Impact analysis
| Area | Effect |
|---|---|
| OS types | Train unit now drives the train; cloud adds a distributed system; phones are a new client |
| Services | Reliable radio communication, fault recovery, identity, logging, remote updates |
| Protection | Partitioning, secure boot, mutual authentication, encryption, access control between lines |

### B. Evaluation of the original design
| Concern | Original plan | Gap |
|---|---|---|
| Response time | Good for local braking | Driving must not depend on radio or cloud timing |
| Reliability | Cluster and one train unit | No driver: needs redundant on-board computers and safe stop |
| Security | Local records and gateways | Radio link, mobile app and shared cloud add attack paths |

### C. Revised plan
```text
TRAIN: [ safety computers, redundant: certified RTOS, partitions ] <-radio-> CONTROL CLUSTER
       [ passenger displays / infotainment: separate unit          ]              |
                                                                        one-way/filtered gateway
PHONE APP --TLS--> CLOUD ticketing + analytics <--------------------------------+
```
- Braking and obstacle response stay on board. Loss of radio leads to a defined safe state.
- Space and time partitioning, or separate hardware; a certified hypervisor only if safety and infotainment must share a board.
- Cloud holds ticketing and analytics, never train control. Data is minimised and pseudonymised; each line sees only what it is allowed to.
- Kiosks keep working in a limited offline mode if the cloud is down.
- Signed, staged updates with rollback, not applied while a train is in service.

### D. Defence
| Choice | Benefit | Trade-off |
|---|---|---|
| On-board safety decisions | No dependence on network delay | More on-board hardware |
| Redundancy | Survives one computer failure | Cost, synchronisation |
| Separate infotainment | Fault and attack isolation | Extra unit and wiring |
| Cloud analytics | Scales across lines | Privacy and outage risk |

Evidence: the 5 ms deadline (Task 1), fault isolation of a microkernel (Task 3), interrupt latency against polling (Task 8) and the need to avoid a single point of failure (Task 2). These are design arguments; certification and timing tests (for example under railway software standard EN 50716) are still required.
