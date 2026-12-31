#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "LogicalPacket.h"   // UdpLibrary (UDP)
#include <string.h>  // memcpy (the real C runtime header)
// 0x0055265a UdpConnection::InternalSend
// member fn, ECX=this (UdpConnection*), RET 0x14 (5 stack args), returns bool
// SEH __EH_prolog (scopetable 0x5db66a) from `new UdpReliableChannel(...)` under /GX


// 0x0055265a
bool UdpLibrary::UdpConnection::InternalSend(UdpChannel channel, const unsigned char* data1, int len1, const unsigned char* data2, int len2)
{
    int avail = mMaxRawPacketSize - mEncryptExpansionBytes - mCrcBytes;
    int total = len1 + len2;

    if ((channel == cUdpChannelUnreliable || channel == cUdpChannelUnreliableUnbuffered) && total > avail)
        channel = cUdpChannelReliable1;
    else if ((channel == cUdpChannelOrdered || channel == cUdpChannelOrderedUnbuffered) && total > avail - 4)
        channel = cUdpChannelReliable1;

    switch (channel) {
    default:
        return false;
    case cUdpChannelReliable1: case cUdpChannelReliable2: case cUdpChannelReliable3: case cUdpChannelReliable4:   // reliable: the channel is created on first use with the manager's config for it
        {
            int idx = channel - cUdpChannelReliable1;
            UdpReliableChannel** channelSlot = &mChannel[idx];
            if (*channelSlot == 0)
                *channelSlot = new UdpLibrary::UdpReliableChannel(idx, this, &mUdpManager->mParams.reliable[idx]);
            LogicalPacket* pkt = mUdpManager->CreatePacket(data1, len1, data2, len2); // 0x00552101
            (*channelSlot)->Send(pkt); // 0x005544b0
            pkt->Release();
        }
        return true;
    case cUdpChannelUnreliable:   // unreliable, buffered
        BufferedSend(data1, len1, data2, len2); // 0x00553d39
        return true;
    case cUdpChannelUnreliableUnbuffered:   // unreliable, sent now
        {
            char* dest = mUdpManager->mSendCryptBuffer[0];
            memcpy(dest, data1, len1);  // 0x005c6c50
            if (data2) memcpy(dest + len1, data2, len2);  // 0x005c6c50
            PhysicalSend((unsigned char*)dest, total);
        }
        return true;
    case cUdpChannelOrdered:   // ordered (type 0x1B with the next mOrderedCountOutgoing2), buffered
        {
            char* dest = mUdpManager->mSendCryptBuffer[0];
            dest[0] = 0; dest[1] = 0x1b;
            mOrderedCountOutgoing2++;
            unsigned short v = (unsigned short)mOrderedCountOutgoing2;
            char* p = dest + 2;
            *p++ = (char)(v >> 8);
            *p = (char)v;
            memcpy(dest + 4, data1, len1);  // 0x005c6c50
            if (data2) memcpy(dest + 4 + len1, data2, len2);  // 0x005c6c50
            BufferedSend((unsigned char*)dest, total + 4, 0, 0); // 0x00553d39
        }
        return true;
    case cUdpChannelOrderedUnbuffered:   // ordered, sent now
        {
            char* dest = mUdpManager->mSendCryptBuffer[0];
            dest[0] = 0; dest[1] = 0x1b;
            mOrderedCountOutgoing2++;
            unsigned short v = (unsigned short)mOrderedCountOutgoing2;
            char* p = dest + 2;
            *p++ = (char)(v >> 8);
            *p = (char)v;
            memcpy(dest + 4, data1, len1);  // 0x005c6c50
            if (data2) memcpy(dest + 4 + len1, data2, len2);  // 0x005c6c50
            PhysicalSend((unsigned char*)dest, total + 4);
        }
        return true;
    }
}
