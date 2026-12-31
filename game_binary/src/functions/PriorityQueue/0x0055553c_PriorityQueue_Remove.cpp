#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "PriorityQueue.h"   // UdpLibrary::PriorityQueue (UDP)

// 0x0055553c PriorityQueue<UdpConnection, ClockStamp>::Remove: takes the connection out of the heap (the last entry fills
// its place and refloats); its mPriorityQueuePosition goes back to -1
namespace UdpLibrary {
// 0x0055553c
template<> UdpLibrary::UdpConnection* PriorityQueue<UdpConnection, __int64>::Remove(UdpLibrary::UdpConnection* itemPtr)   // was PriorityQueue::Remove(int*) (UDP)
{
    if (itemPtr->mPriorityQueuePosition == -1)
        return itemPtr;

    mQueueEnd--;
    int itemIndex = itemPtr->mPriorityQueuePosition;

    if (itemIndex != mQueueEnd) {
        mQueue[itemIndex] = mQueue[mQueueEnd];
        mQueue[itemIndex].entry->mPriorityQueuePosition = itemIndex;
        this->Refloat(mQueue[itemIndex].entry);
    }

    itemPtr->mPriorityQueuePosition = -1;
    return itemPtr;
}
}   // namespace UdpLibrary
