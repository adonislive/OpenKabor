#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)

// 0x00554f24 UdpReliableChannel::IncomingQueueEntry::~IncomingQueueEntry
// UDP: was releaseObj_t::g_0x00554f24 (label releaseObjectIfNotNull). Byte-identical to the
// 2003 source's ~IncomingQueueEntry. The 2003 ~PhysicalPacket is the same code on its first
// field (TAKP's PhysicalPacket has mParent at +0), and eqgame keeps one copy for both (identical-code folding at the
// link; the UdpReliableChannel ctor 0x005541f5 pushes this address for both arrays) -- so this file defines both.
#include "UdpReliableChannel.h"
#include "LogicalPacket.h"   // UdpLibrary::LogicalPacket (UDP)

// 0x00554f24
UdpLibrary::UdpReliableChannel::IncomingQueueEntry::~IncomingQueueEntry() {
    if (mPacket) {
        mPacket->Release();
    }
}

// the same address, folded: ~PhysicalPacket (identical code)
UdpLibrary::UdpReliableChannel::PhysicalPacket::~PhysicalPacket() {
    if (mParent) {
        mParent->Release();
    }
}
