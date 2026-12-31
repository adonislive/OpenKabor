#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"
// 0x005549be UdpReliableChannel::GetChannelStatus

// 0x005549be
void UdpLibrary::UdpReliableChannel::GetChannelStatus(UdpConnection::ChannelStatus* cs) const
{
    cs->totalPendingBytes = mReliableOutgoingBytes + mLogicalBytesQueued;
    cs->queuedPackets = mLogicalPacketsQueued;
    cs->queuedBytes = mLogicalBytesQueued;
    cs->incomingLargeTotal = mBigDataTargetLen;
    int bigDataLen = mBigDataLen;
    cs->oldestUnacknowledgedAge = 0;
    cs->incomingLargeSoFar = bigDataLen;
    cs->duplicatePacketsReceived = mStatDuplicatePacketsReceived;
    cs->resentPacketsAccelerated = mStatResentPacketsAccelerated;
    cs->resentPacketsTimedOut = mStatResentPacketsTimedOut;
    cs->congestionSlowStartThreshhold = mCongestionSlowStartThreshhold;
    cs->congestionWindowSize = mCongestionWindowSize;
    cs->ackAveragePing = mAveragePingTime;

    __int64 nv;
    __int64 t = UdpLibrary::UdpMisc::Clock();
    *(unsigned int*)&nv = (unsigned int)t;
    unsigned int nowHigh = (unsigned int)((unsigned __int64)t >> 32);
    int currentIndex = mReliableOutgoingPendingId;
    PhysicalPacket* e;
    while (currentIndex < mReliableOutgoingId) {
        e = &mPhysicalPackets[currentIndex % mConfig.maxOutstandingPackets];
        if (e->mDataPtr != 0 && e->mFirstTimeStamp != 0) {   // the oldest packet still out
            *((unsigned int*)&nv + 1) = nowHigh;
            __int64 diff = nv - e->mFirstTimeStamp;
            unsigned int timeRemaining;
            if (diff > 2000000000i64) {
                timeRemaining = 2000000000;
            } else {
                timeRemaining = (unsigned int)diff;
            }
            cs->oldestUnacknowledgedAge = timeRemaining;
            return;
        }
        currentIndex++;
    }
}
#pragma optimize("", on)
