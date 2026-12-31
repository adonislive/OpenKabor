#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "PriorityQueue.h"   // UdpLibrary::PriorityQueue (UDP)

// 0x005525e4 UdpConnection::ScheduleTimeNow (2003; our earlier name notifyConnectionIfNeeded)
// 0x005525e4
void UdpLibrary::UdpConnection::ScheduleTimeNow()
{
    int zero = 0;
    if (!mGettingTime) {
        if (mUdpManager) {
            PriorityQueue<UdpConnection, __int64>* eq = mUdpManager->mPriorityQueue;
            if (eq) {
                eq->Add(this, (__int64)zero);
            }
        }
    }
}
