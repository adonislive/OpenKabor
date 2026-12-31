#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)

// 0x00554d91 UdpReliableChannel::AckAllPacket
// member function, RET 8 (2 stack args, second unused)

#pragma optimize("s", on)
#pragma optimize("y", off)

#include "UdpReliableChannel.h"   // was PacketHandler.h (this is UdpReliableChannel::AckAllPacket)
// 0x00554d91
void UdpLibrary::UdpReliableChannel::AckAllPacket(const unsigned char* packetData, int)
{
    const unsigned char* packet = packetData;
    int received = (packet[2] << 8) | packet[3];
    int current = mReliableOutgoingId;
    received |= (current & (int)0xFFFF0000);
    if (received > current) {
        received -= 0x10000;
    }
    int next = mReliableOutgoingPendingId;
    if (next <= received) goto loop_body;
    mAveragePingTime += 400;
    {
        int* ap = &mAveragePingTime;
        *(int*)&packetData = 5000;   // the cap lives in the data parameter's slot
        int* p = (*ap < 5000) ? ap : (int*)&packetData;
        *ap = *p;
    }
loop_test:
    if (next > received) goto loop_done;
loop_body:
    Ack(next); // 0x00554df5
    next++;
    goto loop_test;
loop_done:;
}
