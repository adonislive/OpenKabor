#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x00553a3c UdpConnection::TotalPendingBytes
// member function, no stack params, plain RET: the four channels' pending and queued bytes

// 0x00553a3c
int UdpLibrary::UdpConnection::TotalPendingBytes() const
{
    int total = 0;
    for (int i = 0; i < 4; i++) {
        UdpReliableChannel* q = mChannel[i];
        if (q) {
            total += q->mReliableOutgoingBytes + q->mLogicalBytesQueued;
        }
    }
    return total;
}
