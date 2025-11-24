# Obliq Port Scanner

A simple educational TCP port scanner written in C++.

This project is part of the early groundwork for a Mini-Shodan style recon tool under the **Obliq** offensive cybersecurity and surveillance roadmap.

> ⚠️ This project is in an early stage.  
> It currently performs a basic sequential TCP connect scan on ports **1–1024** for a single IPv4 address.

---

## Features (Current)

- IPv4-only TCP connect() port scanning  
- Command-line target IP input  
- Basic IPv4 validation using inet_pton()  
- 1-second timeout using setsockopt()  
- Sequential scanning of ports 1–1024  
- Prints open ports to stdout  

---

## Build

Requires a C++17-compatible compiler (e.g., g++):
```bash
g++ -std=c++17 -O2 src/scanner.cpp -o scanner
```

## Usage
```bash
./scanner <ip-address>
```

## Example
```bash
./scanner 192.168.1.10
```

Example output:
```
[+] Port 22 is open
[+] Port 80 is open
Scan finished.
```

## How It Works

1. Takes an IPv4 address from the CLI.
2. Validates it using `inet_pton()`.
3. Loops through ports 1 to 1024.
4. For each port:
   - Creates a TCP socket
   - Sets a 1-second timeout
   - Fills a `sockaddr_in` struct
   - Calls `connect()`
   - If `connect()` succeeds → port is open
   - Closes the socket

This is a classic blocking TCP connect scan.

## Legal & Ethical Notice

⚠️ **This tool is intended only for educational use and authorized security testing.**

- Scan **only** systems you own or are explicitly allowed to test.
- Do **not** scan random external networks.
- The author takes **no responsibility** for misuse.

## Roadmap

Planned improvements:

- Add CLI port-range support
- Configurable timeout
- Add multithreading
  - Add a small thread pool
- CIDR scanning (e.g., `192.168.1.0/24`)
- Better timeout handling using non-blocking sockets + `select()`
- Basic banner grabbing
- JSON or SQLite output
- Better error reporting

## Goals

This project supports the broader **Obliq** mission:

- Build intuition for low-level C++ network programming
- Understand how tools like Nmap and Shodan operate
- Develop foundational recon capabilities

## License

Licensed under the MIT License.

See the `LICENSE` file for details.
