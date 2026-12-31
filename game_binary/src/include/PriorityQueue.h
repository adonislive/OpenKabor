// PriorityQueue.h -- UdpLibrary's priority queue (source UDP).
// The 2003 UdpLibrary source's priority.hpp: PriorityQueueMember (the base UdpConnection derives from; its ctor sets
// the position to -1, which is the first store of both UdpConnection constructors) and the class template
// PriorityQueue<T, P>. eqgame has one instantiation, PriorityQueue<UdpConnection, UdpMisc::ClockStamp> (Mac symbol
// __ZN10UdpLibrary13PriorityQueueINS_13UdpConnectionExE7RefloatEPS1_); its members are defined as explicit
// specializations, one per file (template form). Layout from the definers (0x0c bytes).
#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

namespace UdpLibrary {

class PriorityQueueMember {
public:
    PriorityQueueMember() { mPriorityQueuePosition = -1; }
    int mPriorityQueuePosition;                             // +0x00 (-1 = not in the queue)
};

template<class T, class P> class PriorityQueue {
public:
    struct QueueEntry {                                     // 0x10 bytes (2003 priority.hpp)
        T* entry;                                           // +0x00
        P  priority;                                        // +0x08  the time the entry is due; the queue's top is the earliest
    };

    PriorityQueue(int queueSize);                           // 0x00555490
    T* Add(T* entry, P priority);                           // 0x005554bc
    T* Remove(T* entry);                                    // 0x0055553c
    void Refloat(T* entry);                                 // 0x005556ff

    QueueEntry* mQueue;                                     // +0x00  the heap of entries
    int   mQueueSize;                                       // +0x04
    int   mQueueEnd;                                        // +0x08
};                                                          // 0x0c bytes

}   // namespace UdpLibrary

#endif // PRIORITYQUEUE_H