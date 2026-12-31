#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x00552209 UdpManager::PacketHistoryEntry::~PacketHistoryEntry (2003; our earlier name freeMemoryAndDelete); SimulateQueueEntry's destructor is folded on it
// 0x00552209
UdpLibrary::UdpManager::PacketHistoryEntry::~PacketHistoryEntry()
{
    ::operator delete(mBuffer);  // 0x005c63b3
}

// 0x00552209 (also: ~SimulateQueueEntry -- ~UdpManager deletes its simulate queue with it; the same code as
// ~PacketHistoryEntry, so eqgame keeps one copy; the decided form for identical-code folds: both defined here)
UdpLibrary::UdpManager::SimulateQueueEntry::~SimulateQueueEntry()
{
    ::operator delete(mData);
}
