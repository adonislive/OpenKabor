// 0x0055402d UdpConnection::EncryptXor -- a 2-value loop (keeps the raw input live, like DecryptXor 0x0055406f): int v=*src; *dst=v^key; key=v^key
#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x0055402d
int UdpLibrary::UdpConnection::EncryptXor(unsigned char* destData, const unsigned char* sourceData, int len)
{
    const unsigned char* src = sourceData;
    unsigned char* dst = destData;
    const unsigned char* end = src + len;
    int key = mEncryptCode;
    while (src + 4 <= end) {
        int v = *(const int*)src;
        *(int*)dst = v ^ key;
        key = v ^ key;
        src += 4;
        dst += 4;
    }
    while (src != end) {
        *dst = (unsigned char)(*src ^ key);
        ++dst;
        ++src;
    }
    return len;
}
