#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)

// 0x00554f1e UdpReliableChannel::PhysicalPacket::PhysicalPacket (6 bytes)
// Bytes: 8b c1 83 20 00 c3
//   mov eax, ecx
//   and [eax], 0
//   ret
// UDP: was PacketHandler::initializeStringTableEntry_next. The UdpReliableChannel ctor
// 0x005541f5 builds its 0x30-B array (this+0x68) with this ctor; 2003: PhysicalPacket() { mParent = nullptr; }
//. Twin: 0x00554f14 (10B, IncomingQueueEntry / StringItem) zeros 2 fields.
#include "UdpReliableChannel.h"

// 0x00554f1e
UdpLibrary::UdpReliableChannel::PhysicalPacket::PhysicalPacket() {
    mParent = 0;
}
