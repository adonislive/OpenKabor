#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "PointerDeque.h"   // UdpLibrary::PointerDeque (UDP)
#include "LogicalPacket.h"   // UdpLibrary::LogicalPacket (UDP)
namespace UdpLibrary { class LogicalPacket; }
// 0x00554455 UdpReliableChannel::~UdpReliableChannel

// 0x00554455
UdpLibrary::UdpReliableChannel::~UdpReliableChannel()
{
    const LogicalPacket* item;
    while ((item = mLogicalPackets->PopLeft()) != 0) {   // 0x0055566c
        item->Release();
    }
    PointerDeque<const LogicalPacket>* q = mLogicalPackets;
    if (q) {   // 2003: delete mLogicalPackets (~PointerDeque frees its entries array)
        ::operator delete(q->mEntries);  // 0x005c63b3
        ::operator delete(q);  // 0x005c63b3
    }
    delete[] mPhysicalPackets;   // 2003: delete[] mPhysicalPackets (vector deleting dtor 0x005543bf)
    delete[] mReliableIncoming;  // 2003: delete[] mReliableIncoming (vector deleting dtor 0x0055440a)
    ::operator delete(mBigDataPtr);  // 0x005c63b3
}
