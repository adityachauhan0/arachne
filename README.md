# Arachne: User-space TCP/IP Stack

Arachne is a high-performance, user-space TCP/IP stack implemented in C++17. It demonstrates the fundamentals of network protocol handling, from Ethernet frames to higher-level protocols like ARP, IP, and ICMP.

## Features
- **Ethernet Frame Handling**: Parsing and construction of standard Ethernet II frames.
- **ARP (Address Resolution Protocol)**: Responds to ARP requests to manage IP-to-MAC mapping.
- **IPv4 Stack**: Basic IP header validation and routing logic.
- **ICMP (Internet Control Message Protocol)**: Full Echo Request/Reply (Ping) support.
- **TAP Interface Integration**: Connects to the Linux kernel via `/dev/net/tun` for real-world packet exchange.
- **Zero-copy Principles**: Designed for low-latency buffer management.

## Getting Started

### Prerequisites
- Linux environment
- C++17 compatible compiler (GCC/Clang)
- CMake 3.10+
- `sudo` privileges (to create the TAP device)

### Building
```bash
mkdir build && cd build
cmake ..
make
```

### Running
First, set up the TAP device:
```bash
sudo ip tuntap add dev tap0 mode tap
sudo ip addr add 10.0.0.2/24 dev tap0
sudo ip link set tap0 up
```

Run Arachne:
```bash
sudo ./arachne
```

Test it by pinging the stack from your host:
```bash
ping 10.0.0.1
```

## Architecture
Arachne uses a clean, modular architecture where each protocol layer is handled by its own component:
- `TapDevice`: Manages the low-level descriptor and IO.
- `EthernetHandler`: Dispatches packets based on EtherType.
- `ArpHandler`: Maintains state and responds to queries.
- `IpHandler`: Validates checksums and dispatches to sub-protocols.
- `IcmpHandler`: Handles control messages.

## License
MIT
