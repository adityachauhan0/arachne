#pragma once
#include <cstdint>
#include <arpa/inet.h>
#include "tap.h"

#define IP_V4 4
#define IP_PROTO_ICMP 1
#define IP_PROTO_UDP 17

struct ip_hdr {
    uint8_t version_ihl;
    uint8_t tos;
    uint16_t len;
    uint16_t id;
    uint16_t frag_off;
    uint8_t ttl;
    uint8_t proto;
    uint16_t csum;
    uint32_t saddr;
    uint32_t daddr;
} __attribute__((packed));

void handle_ip(TapDevice& tap, uint8_t* buf, int len);
