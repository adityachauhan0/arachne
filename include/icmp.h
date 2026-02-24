#pragma once
#include <cstdint>
#include "tap.h"

#define ICMP_V4_ECHO_REQUEST 8
#define ICMP_V4_ECHO_REPLY 0

struct icmp_v4 {
    uint8_t type;
    uint8_t code;
    uint16_t csum;
    uint16_t id;
    uint16_t seq;
    uint8_t data[];
} __attribute__((packed));

void handle_icmp(TapDevice& tap, uint8_t* buf, int len);
