#include "icmp.h"
#include "ip.h"
#include "ethernet.h"
#include "utils.h"
#include <cstring>
#include <iostream>

void handle_icmp(TapDevice& tap, uint8_t* buf, int len) {
    struct eth_hdr* eth = (struct eth_hdr*)buf;
    struct ip_hdr* ip = (struct ip_hdr*)(buf + sizeof(struct eth_hdr));
    struct icmp_v4* icmp = (struct icmp_v4*)(buf + sizeof(struct eth_hdr) + sizeof(struct ip_hdr));

    if (icmp->type != ICMP_V4_ECHO_REQUEST) return;

    std::cout << "ICMP Echo Request from " << inet_ntoa(*(struct in_addr*)&ip->saddr) << std::endl;

    // Swap MACs
    uint8_t tmp_mac[6];
    std::memcpy(tmp_mac, eth->dmac, 6);
    std::memcpy(eth->dmac, eth->smac, 6);
    std::memcpy(eth->smac, tmp_mac, 6);

    // Swap IPs
    uint32_t tmp_ip = ip->daddr;
    ip->daddr = ip->saddr;
    ip->saddr = tmp_ip;

    // Build Echo Reply
    icmp->type = ICMP_V4_ECHO_REPLY;
    icmp->csum = 0;
    int icmp_len = ntohs(ip->len) - sizeof(struct ip_hdr);
    icmp->csum = checksum(icmp, icmp_len);

    // Recalculate IP checksum
    ip->csum = 0;
    ip->csum = checksum(ip, sizeof(struct ip_hdr));

    tap.write(buf, len);
}
