#pragma once
#include <cstdint>
#include <arpa/inet.h>

#define ETH_ADDR_LEN 6
#define ETH_P_IP 0x0800
#define ETH_P_ARP 0x0806

struct eth_hdr {
    uint8_t dmac[ETH_ADDR_LEN];
    uint8_t smac[ETH_ADDR_LEN];
    uint16_t ethertype;
} __attribute__((packed));
