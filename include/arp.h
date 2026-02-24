#pragma once
#include "ethernet.h"
#include "tap.h"

#define ARP_ETHERNET 0x0001
#define ARP_IPV4 0x0800
#define ARP_REQUEST 0x0001
#define ARP_REPLY 0x0002

struct arp_hdr {
    uint16_t hwtype;
    uint16_t protype;
    uint8_t hwsize;
    uint8_t prosize;
    uint16_t opcode;
    uint8_t smac[ETH_ADDR_LEN];
    uint32_t sip;
    uint8_t dmac[ETH_ADDR_LEN];
    uint32_t dip;
} __attribute__((packed));

void handle_arp(TapDevice& tap, uint8_t* buf, int len);
