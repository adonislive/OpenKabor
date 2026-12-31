#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)

// 0x00553472 UdpReliableChannel::AckPacket
// member-function byte-combo functions also follow the *p++ vs p[N] rule.
// p[N] (read-ahead, compiler folds offset into byte read addressing) gives
// packetData->EDX, cs->EAX, newSeq->ECX cascade with SUB ECX long-form (+1B).
// *p++ (post-increment dereference) keeps p in EAX, allowing cs->EDX, newSeq->EAX,
// SUB EAX short-form.
// Mechanism: post-increment forces p to remain a live "modifiable pointer" var,
// raising its weight in c2.dll's color.c node ordering above the cs use chain,
// so packetData wins EAX (first preference) and cs picks EDX. The whole cascade
// (CH/CL byte combo, MOV cs working copy to EAX, SUB EAX short form) follows.
// Pattern: int* p = base + N0; T b0 = *p++; T b1 = *p; (or further *p++).

#include "UdpReliableChannel.h"   // was PacketHandler.h (this is UdpReliableChannel::AckPacket)
// 0x00553472
void UdpLibrary::UdpReliableChannel::AckPacket(const unsigned char* packetData, int)
{
    const unsigned char* p = packetData + 2;
    unsigned char b2 = *p++;
    unsigned char b3 = *p;
    int seq = (b2 << 8) | b3;
    int current = mReliableOutgoingId;
    int newSeq = (current & (int)0xFFFF0000) | seq;
    if (newSeq > current) {
        newSeq -= 0x10000;
    }
    Ack(newSeq); // 0x00554df5
}
