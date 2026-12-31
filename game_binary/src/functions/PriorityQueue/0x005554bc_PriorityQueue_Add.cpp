// 0x005554bc PriorityQueue<UdpConnection, ClockStamp>::Add
// member function (RET 0xc, ECX=this), connection + __int64 scheduledTime (3 stack slots): queues the connection, or
// re-times it if it is queued; the position each connection keeps is its PriorityQueueMember::mPriorityQueuePosition
#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "PriorityQueue.h"   // UdpLibrary::PriorityQueue (UDP)

#pragma optimize("y", off)

namespace UdpLibrary {
// 0x005554bc
template<> UdpLibrary::UdpConnection* PriorityQueue<UdpConnection, __int64>::Add(UdpLibrary::UdpConnection* connection, __int64 scheduledTime)   // UDP; 0x005554bc
{
    if (connection->mPriorityQueuePosition == -1) {
        if (mQueueEnd >= mQueueSize)
            return 0;
        mQueue[mQueueEnd].entry = connection;
        mQueue[mQueueEnd].priority = scheduledTime;
        mQueue[mQueueEnd].entry->mPriorityQueuePosition = mQueueEnd;
        mQueueEnd++;
    } else {
        if (mQueue[connection->mPriorityQueuePosition].priority == scheduledTime)
            return connection;
        mQueue[connection->mPriorityQueuePosition].priority = scheduledTime;
    }
    this->Refloat(connection);
    return connection;
}
}   // namespace UdpLibrary
