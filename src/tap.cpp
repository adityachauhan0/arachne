#include "tap.h"
#include <iostream>
#include <cstring>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <linux/if.h>
#include <linux/if_tun.h>
#include <unistd.h>

TapDevice::TapDevice(const std::string& dev) {
    struct ifreq ifr;
    int fd_temp;

    if ((fd_temp = open("/dev/net/tun", O_RDWR)) < 0) {
        perror("Opening /dev/net/tun");
        exit(1);
    }

    std::memset(&ifr, 0, sizeof(ifr));
    ifr.ifr_flags = IFF_TAP | IFF_NO_PI;
    std::strncpy(ifr.ifr_name, dev.c_str(), IFNAMSIZ);

    if (ioctl(fd_temp, TUNSETIFF, (void *)&ifr) < 0) {
        perror("ioctl(TUNSETIFF)");
        close(fd_temp);
        exit(1);
    }

    fd = fd_temp;
    std::cout << "Successfully opened TAP device: " << dev << std::endl;
}

TapDevice::~TapDevice() {
    if (fd >= 0) close(fd);
}

int TapDevice::read(uint8_t* buf, int len) {
    return ::read(fd, buf, len);
}

int TapDevice::write(const uint8_t* buf, int len) {
    return ::write(fd, buf, len);
}
