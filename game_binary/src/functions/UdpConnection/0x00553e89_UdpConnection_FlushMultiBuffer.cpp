#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x00553e89 UdpConnection::FlushMultiBuffer
// 0x00553e89
void UdpLibrary::UdpConnection::FlushMultiBuffer()
{
    char* start = mMultiBufferData;
    int length = mMultiBufferPtr - start;
    if (length > 2) {
        if ((unsigned char)start[2] + 3 == length)   // one packet in the buffer: send it without the multi header
            PhysicalSend((unsigned char*)(start + 3), length + -3);
        else
            PhysicalSend((unsigned char*)(start), length);
    }
    mMultiBufferPtr = mMultiBufferData;
}
