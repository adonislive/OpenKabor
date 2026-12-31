// UdpIpAddress.h -- shared class header. UdpLibrary::UdpIpAddress, a 4-byte IPv4 address value.
//
// its ctor 0x005511e1 is byte-identical to the 2003 source's UdpIpAddress::UdpIpAddress(unsigned
// int); 0x005511e1
// mIp is public here (2003: protected) because the callers read it.
#ifndef UDPIPADDRESS_H
#define UDPIPADDRESS_H

namespace UdpLibrary {

class UdpIpAddress {
public:
    UdpIpAddress(unsigned int ip = 0);                      // 0x005511e1
    unsigned int mIp;                                       // +0x00
};                                                          // 0x04 bytes

}   // namespace UdpLibrary

#endif // UDPIPADDRESS_H
