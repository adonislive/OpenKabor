#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"
// 0x005518d3 UdpManager::GiveTime (Mac, 2003)
// member function, ECX=this (ESI), RET 8 cleans 2 stack args, returns bool (flag)


#include "UdpManager.h"
#include "PriorityQueue.h"
// 0x005518d3
bool UdpLibrary::UdpManager::GiveTime(int maxPollingTime, bool giveConnectionsTime)
{
    bool flag;
    int count;
    __int64 now;
    UdpConnection* conn;

    mRefCount++;
    mIterations += 1;
    flag = false;

    if (maxPollingTime != 0) {
        now = UdpLibrary::UdpMisc::Clock();
        PacketHistoryEntry* pkt = ActualReceive();   // 0x00551bd6
        if (pkt != 0) {
            flag = true;
            do {
                __int64 last = mLastEmptySocketBufferStamp;
                __int64 e1 = UdpLibrary::UdpMisc::Clock() - last;
                mProcessingInducedLag = (e1 > 2000000000) ? 2000000000 : (int)e1;
                if (pkt->mLen > 0)
                    ProcessRawPacket(pkt);
                __int64 e2 = UdpLibrary::UdpMisc::Clock() - now;
                int elapsed = (e2 > 2000000000) ? 2000000000 : (int)e2;
                if (elapsed >= maxPollingTime) goto after;
                pkt = ActualReceive();   // 0x00551bd6
            } while (pkt != 0);
        }
        mLastEmptySocketBufferStamp = UdpLibrary::UdpMisc::Clock();
after:
        ProcessIcmpErrors();   // 0x0043777e
    }

    if (giveConnectionsTime) {
        if (mPriorityQueue != 0) {
            count = 0;
            now = UdpLibrary::UdpMisc::Clock();
            for (;;) {
                PriorityQueue<UdpConnection, __int64>* heap = mPriorityQueue;
                conn = (heap->mQueueEnd > 0 && heap->mQueue[0].priority <= now)
                             ? heap->Remove(heap->mQueue[0].entry) : 0; // 0x0055553c
                if (conn == 0) break;
                conn->mRefCount++;
                conn->GiveTime();
                conn->Release(); // 0x0049cc96
                count++;
            }
            mPriorityQueueProcessed += count;
            mPriorityQueuePossible += mConnectionListCount;
        } else {
            for (conn = mConnectionList; conn != 0; conn = conn->mNextConnection)
                conn->GiveTime();
        }
        ProcessDisconnectPending();
    }

    if (mSimulateQueueStart != 0) {
        if (UdpLibrary::UdpMisc::Clock() >= mSimulateNextOutgoingTime) {
            SimulateQueueEntry* node = mSimulateQueueStart;
            mSimulateQueueStart = node->mNext;
            mSimulateNextOutgoingTime = UdpLibrary::UdpMisc::Clock() + (node->mDataLen * 1000 / mParams.simulateOutgoingByteRate);
            ActualSendHelper(node->mData, node->mDataLen, node->mIp, node->mPort);   // 0x00551ed8
            UdpConnection* c = AddressGetConnection(node->mIp, node->mPort);   // 0x0055209d
            if (c != 0)
                c->mSimulateQueueBytes -= node->mDataLen;
            mSimulateQueueBytes -= node->mDataLen;
            delete node;   // 0x00552209, 0x005c63b3
        }
    }

    Release();
    return flag;
}
