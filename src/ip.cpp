#include "ip.h"
#include "icmp.h"
#include <iostream>
#include <cstring>

void handle_ip(TapDevice& tap, uint8_t* buf, int len) {
    struct ip_hdr* ip = (struct ip_hdr*)(buf + 14); // 14 for Ethernet header

    if (ip->proto == IP_PROTO_ICMP) {
        handle_icmp(tap, buf, len);
    }
}
