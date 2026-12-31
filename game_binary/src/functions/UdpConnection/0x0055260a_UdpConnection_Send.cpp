#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x0055260a
bool UdpLibrary::UdpConnection::Send(UdpChannel channel, const void* data, int dataLen)
{
    int zero = 0;

    do {
        if (mStatus != 1) break;
        if (dataLen == zero) break;

        mUdpManager->mApplicationPacketsSent++;
        mApplicationPacketsSent++;

        if (*(const unsigned char*)data == (unsigned char)zero) {   // data starting with 0 gets a leading 0, so it isn't taken for a control packet
            unsigned char zeroByte = (unsigned char)zero;
            return InternalSend(channel, &zeroByte, 1, (const unsigned char*)data, dataLen);   // 0x0055265a
        } else {
            return InternalSend(channel, (const unsigned char*)data, dataLen, (const unsigned char*)zero, zero);   // 0x0055265a
        }
    } while (0);

    return false;
}
