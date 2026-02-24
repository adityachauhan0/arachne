#include "arp.h"
#include <iostream>
#include <cstring>

static uint8_t MY_MAC[6] = {0x00, 0x0c, 0x29, 0x01, 0x02, 0x03};
static uint32_t MY_IP = 0x0100000a; // 10.0.0.1 in hex (network byte order)

void handle_arp(TapDevice& tap, uint8_t* buf, int len) {
    struct eth_hdr* eth = (struct eth_hdr*)buf;
    struct arp_hdr* arp = (struct arp_hdr*)(buf + sizeof(struct eth_hdr));

    if (ntohs(arp->opcode) != ARP_REQUEST) return;

    // Check if target IP matches our IP
    if (arp->dip != MY_IP) return;

    std::cout << "ARP Request received from " << inet_ntoa(*(struct in_addr*)&arp->sip) << std::endl;

    // Build ARP Reply
    struct eth_hdr reply_eth;
    std::memcpy(reply_eth.dmac, eth->smac, 6);
    std::memcpy(reply_eth.smac, MY_MAC, 6);
    reply_eth.ethertype = htons(ETH_P_ARP);

    struct arp_hdr reply_arp;
    reply_arp.hwtype = htons(ARP_ETHERNET);
    reply_arp.protype = htons(ARP_IPV4);
    reply_arp.hwsize = 6;
    reply_arp.prosize = 4;
    reply_arp.opcode = htons(ARP_REPLY);
    std::memcpy(reply_arp.smac, MY_MAC, 6);
    reply_arp.sip = MY_IP;
    std::memcpy(reply_arp.dmac, arp->smac, 6);
    reply_arp.dip = arp->sip;

    uint8_t reply_buf[sizeof(struct eth_hdr) + sizeof(struct arp_hdr)];
    std::memcpy(reply_buf, &reply_eth, sizeof(reply_eth));
    std::memcpy(reply_buf + sizeof(reply_eth), &reply_arp, sizeof(reply_arp));

    tap.write(reply_buf, sizeof(reply_buf));
}
