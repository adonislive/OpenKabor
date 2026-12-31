#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"
#include "LogicalPacket.h"   // UdpLibrary::LogicalPacket (UDP)
// 0x00554df5 UdpReliableChannel::Ack: frees an acknowledged packet's slot (growing the congestion window and
// sampling the ping when it was sent once), then moves mReliableOutgoingPendingId past the acknowledged slots.

#pragma optimize("s", on)
#pragma optimize("y", off)


#include "UdpReliableChannel.h"
// 0x00554df5
void UdpLibrary::UdpReliableChannel::Ack(int sequenceNumber)
{
    if (sequenceNumber >= mReliableOutgoingPendingId && sequenceNumber < mReliableOutgoingId) {
    PhysicalPacket* packetData = mPhysicalPackets + sequenceNumber % mConfig.maxOutstandingPackets;
    if (packetData->mDataPtr != 0) {
    if (mMaxxedOutCurrentWindow != 0) {
        int* rttPtr = &mCongestionWindowSize;
        int windowSize = mCongestionWindowSize;
        int maxDataBytes = mMaxDataBytes;
        if (windowSize < mCongestionSlowStartThreshhold) {
            *rttPtr = maxDataBytes + windowSize;
        } else {
            sequenceNumber = (maxDataBytes * maxDataBytes) / windowSize;
            int one = 1;
            int* vp = (sequenceNumber > one) ? &sequenceNumber : &one;
            *rttPtr = windowSize + *vp;
        }
        if (mCongestionWindowLargest >= *rttPtr)
            rttPtr = &mCongestionWindowLargest;
        mCongestionWindowLargest = *rttPtr;
    }
    if (packetData->mLastTimeStamp == packetData->mFirstTimeStamp) {   // sent once: a clean ping sample
        __int64 oldTime = packetData->mFirstTimeStamp;
        __int64 diff = UdpLibrary::UdpMisc::Clock() - oldTime;
        int adjustedTimeDiff = (diff > 2000000000) ? 2000000000 : (int)diff;
        mAveragePingTime = (adjustedTimeDiff + mAveragePingTime * 3) / 4;
    }
    mLastTimeStampAcknowledged = packetData->mFirstTimeStamp;
    mReliableOutgoingBytes -= packetData->mDataLen;
    const LogicalPacket* obj = packetData->mParent;
    packetData->mDataLen = 0;
    packetData->mDataPtr = 0;
    obj->Release();
    packetData->mParent = 0;
    if (mReliableOutgoingPendingId < mReliableOutgoingId) {
        int next;
        while (mReliableOutgoingPendingId < mReliableOutgoingId) {
            if ((mPhysicalPackets + mReliableOutgoingPendingId % mConfig.maxOutstandingPackets)->mDataPtr != 0)
                return;
            next = mReliableOutgoingPendingId + 1;
            mReliableOutgoingPendingId = next;
        }
        return;
    }
    }
    }
}
