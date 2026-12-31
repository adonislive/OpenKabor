#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)

// 0x00554f14 UdpReliableChannel::IncomingQueueEntry::IncomingQueueEntry, and StringItem::StringItem (MMOBUGS), the same code, after it
// (UDP; 2003: mPacket = nullptr; mMode = cReliablePacketModeReliable) -- the UdpReliableChannel ctor 0x005541f5
// builds its 8-B array (this+0x88) with this address; eqgame keeps one copy (identical-code folding at the link).
#include "UdpReliableChannel.h"

UdpLibrary::UdpReliableChannel::IncomingQueueEntry::IncomingQueueEntry() {   // 0x00554f14
    mPacket = 0;
    mMode = cReliablePacketModeReliable;
}

// the same address, folded: StringItem::StringItem (MMOBUGS) is the same code
// on the shared StringTable.h.
#include "StringTable.h"

StringItem::StringItem()
{
    ID = 0;
    String = 0;
}
