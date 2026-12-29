## Task 4 - Operating-System Services

Y = needed, L = limited, N = removed

| Service | Train | Display | Kiosk | Handheld | Control | CCTV | Link |
|---|---|---|---|---|---|---|---|
| User interface | L | L | Y | Y | Y | L | N |
| Program execution | L | Y | Y | Y | Y | Y | Y |
| I/O operations | Y | Y | Y | Y | Y | Y | Y |
| File system | L | L | L | Y | Y | Y | L |
| Communication | Y | Y | Y | Y | Y | Y | Y |
| Error detection | Y | Y | Y | Y | Y | Y | Y |
| Resource allocation | L | L | L | Y | Y | Y | L |
| Accounting | N | N | Y | L | Y | Y | Y |
| Protection and security | Y | Y | Y | Y | Y | Y | Y |

**Train unit:** remove desktop GUI, accounting, user logins, dynamic program installation and general file services. Keep fault logging, error detection and protection. This saves memory and reduces unpredictable background work.

**Control room:** all services are essential, especially file system, communication, error detection, accounting (audit) and security.

**Card-payment data:** the payment program runs as a separate process and user. Paging gives it its own address space, file permissions block other users, and data passes only through a controlled channel. Card data is encrypted and not stored longer than needed.

### Alternative: full desktop OS on kiosks
| Criterion | Reduced embedded OS | Full desktop OS |
|---|---|---|
| Memory and storage | O(K + S_needed), smaller | O(K + S_all), typically several GB |
| Start-up after power cut | O(s) for s needed services | O(S) for S services, S >> s |
| Security updates | Proportional to p installed packages | Proportional to P, P >> p |

The bounds for start-up assume services start one after another.
**Judgement:** use the reduced embedded OS.
