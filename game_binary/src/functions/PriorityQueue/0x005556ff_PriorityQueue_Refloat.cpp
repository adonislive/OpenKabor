#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "PriorityQueue.h"   // UdpLibrary::PriorityQueue (UDP)

// 0x005556ff PriorityQueue<UdpConnection, ClockStamp>::Refloat: moves the entry up while it is due before its parent,
// else down while a child is due first; every move stores the new positions in mPriorityQueuePosition
namespace UdpLibrary {
// 0x005556ff
template<> void PriorityQueue<UdpConnection, __int64>::Refloat(UdpLibrary::UdpConnection* entry)   // UDP; 0x005556ff
{
    int spot = entry->mPriorityQueuePosition;
    bool tryDown = true;
    int downSpot1;
    int downSpot2;
    QueueEntry* pEntry;
    __int64* priorityPtr;
    QueueEntry hold;
    QueueEntry hold2;

    {
        while (0 < spot) {
            int newSpot = (spot - 1) / 2;
            QueueEntry* q = mQueue;
            pEntry = &q[spot];
            priorityPtr = &q[newSpot].priority;
            if (pEntry->priority >= *priorityPtr) break;

            hold = *pEntry;
            tryDown = false;
            *pEntry = mQueue[(spot - 1) / 2];
            mQueue[(spot - 1) / 2] = hold;
            mQueue[spot].entry->mPriorityQueuePosition = spot;
            mQueue[(spot - 1) / 2].entry->mPriorityQueuePosition = newSpot;
            spot = newSpot;
        }

        if (!tryDown) return;
    }

    for (;;) {
        downSpot1 = spot * 2 + 1;
        if (downSpot1 >= mQueueEnd) return;
        downSpot2 = spot * 2 + 2;

        UdpLibrary::UdpConnection* sel;
        QueueEntry* chosen;

        if (downSpot2 < mQueueEnd) {
            chosen = &mQueue[downSpot2];
            priorityPtr = &mQueue[downSpot1].priority;
            if (*priorityPtr < chosen->priority) goto LEFT;

            pEntry = &mQueue[spot];
            priorityPtr = &pEntry->priority;
            if (chosen->priority >= *priorityPtr) return;

            hold = *pEntry;
            *pEntry = *chosen;
            mQueue[downSpot2] = hold;
            mQueue[spot].entry->mPriorityQueuePosition = spot;
            sel = mQueue[downSpot2].entry;
            spot = downSpot2;
        }
        else {
LEFT:
            chosen = &mQueue[downSpot1];
            pEntry = &mQueue[spot];
            priorityPtr = &pEntry->priority;
            if (chosen->priority >= *priorityPtr) return;

            hold2 = *pEntry;
            *pEntry = *chosen;
            mQueue[downSpot1] = hold2;
            mQueue[spot].entry->mPriorityQueuePosition = spot;
            sel = mQueue[downSpot1].entry;
            spot = downSpot1;
        }
        sel->mPriorityQueuePosition = spot;
    }
}
}   // namespace UdpLibrary
