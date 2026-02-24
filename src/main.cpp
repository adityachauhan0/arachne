#include <iostream>
#include <vector>
#include <arpa/inet.h>
#include "tap.h"
#include "ethernet.h"
#include "arp.h"
#include "ip.h"

int main() {
    TapDevice tap("tap0");
    std::vector<uint8_t> buffer(1600);

    std::cout << "Arachne: User-space TCP/IP Stack started." << std::endl;
    std::cout << "Listening on tap0 (IP: 10.0.0.1, MAC: 00:0c:29:01:02:03)" << std::endl;

    while (true) {
        int nread = tap.read(buffer.data(), buffer.size());
        if (nread < 0) {
            perror("tap.read");
            break;
        }

        struct eth_hdr* eth = (struct eth_hdr*)buffer.data();
        uint16_t ethertype = ntohs(eth->ethertype);

        if (ethertype == ETH_P_ARP) {
            handle_arp(tap, buffer.data(), nread);
        } else if (ethertype == ETH_P_IP) {
            handle_ip(tap, buffer.data(), nread);
        }
    }

    return 0;
}
