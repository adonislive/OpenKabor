
// 0x00555490 PriorityQueue<UdpConnection, ClockStamp>::PriorityQueue
// member function, 1 stack arg (int count), RET 4, returns this: the heap of numSlots entries, empty
#include <string.h>  // memset (the real C runtime header)

#include "PriorityQueue.h"   // UdpLibrary::PriorityQueue (UDP)
namespace UdpLibrary {
class UdpConnection;
// 0x00555490
template<> PriorityQueue<UdpConnection, __int64>::PriorityQueue(int numSlots)   // UDP
{
    mQueueEnd = 0;
    mQueueSize = numSlots;
    void* mem = ::operator new(numSlots << 4);  // 0x005c675d
    mQueue = (QueueEntry*)mem;
    memset(mem, 0, 4);  // 0x005c6810
}
}   // namespace UdpLibrary
