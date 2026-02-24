#pragma once
#include <string>
#include <vector>
#include <cstdint>

class TapDevice {
public:
    TapDevice(const std::string& dev);
    ~TapDevice();

    int read(uint8_t* buf, int len);
    int write(const uint8_t* buf, int len);

private:
    int fd;
};
