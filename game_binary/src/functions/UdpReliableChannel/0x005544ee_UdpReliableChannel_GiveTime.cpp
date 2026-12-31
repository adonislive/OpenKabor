#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "PointerDeque.h"   // UdpLibrary::PointerDeque (UDP)
#include "LogicalPacket.h"   // UdpLibrary::LogicalPacket (UDP)
#include "UdpMisc.h"
// 0x005544ee UdpReliableChannel::GiveTime
// member function, this=ESI, /Os base, no stack args, returns int (the time until it wants to run again)
// 1. waits out the trickle rate; 2. moves logical packets (or fragments of them) from the queue into free
// physical-packet slots; 3. sends every slot that is due (new, or its resend delay passed), within the
// congestion window; a resend adjusts the window and the ping (accelerated if a later packet was acked,
// else a timeout); a packet unacked past the manager's oldestUnacknowledgedTimeout disconnects (reason 8).

// UdpLibrary::UdpMisc::PutValue32 0x005525be (UdpMisc.h)

// 0x005544ee
int UdpLibrary::UdpReliableChannel::GiveTime()
{
    int currentIndex;
    int totalBytesToSend;
    int totalBytesSent;
    int index;
    __int64 currentTime = UdpLibrary::UdpMisc::Clock();
    PhysicalPacket* resendList[256];
    unsigned char packetHeader[0x100];


    if (mConfig.trickleRate > 0) {
        __int64 d = currentTime - mTrickleLastSend;
        unsigned int elapsed = (unsigned int)d;
        if (d > 2000000000i64) elapsed = 2000000000;
        int remaining = mConfig.trickleRate - elapsed;
        if (remaining > 0)
            return remaining;
    }

    int packetIndexArray = mReliableOutgoingId - mReliableOutgoingPendingId;
    while (packetIndexArray < mConfig.maxOutstandingPackets) {
        {
            // label: the queue is read through a pinned pointer -- the original re-reads mEntriesCount / mEntries for the peek after
            // the empty check; read plainly (a local, or mLogicalPackets-> each time) measured 1220 B, not 1232 B.
            volatile PointerDeque<const LogicalPacket>* queue = mLogicalPackets;
            if (queue->mEntriesCount == 0 ||
                queue->mEntries[queue->mOffsetLeft] == 0)
                break;
            PhysicalPacket* packetEntry = &mPhysicalPackets[mReliableOutgoingId % mConfig.maxOutstandingPackets];
            const LogicalPacket* packetData;
            if (queue->mEntriesCount == 0)
                packetData = 0;
            else
                packetData = queue->mEntries[queue->mOffsetLeft];
            packetEntry->mParent = packetData;
            packetData->AddRef();
            packetEntry->mFirstTimeStamp = 0;
            packetEntry->mLastTimeStamp = 0;
            packetEntry->mResendDelay = 0;
            currentIndex = packetEntry->mParent->GetDataLen();
            totalBytesToSend = (int)packetEntry->mParent->GetDataPtr();
            totalBytesSent = currentIndex - mFragmentNextPos;
            int* sel = &mMaxDataBytes;
            if (*sel >= totalBytesSent)
                sel = &totalBytesSent;
            index = *sel;
            packetEntry->mDataPtr = (char*)(mFragmentNextPos + totalBytesToSend);
            packetEntry->mReliableId = mReliableOutgoingId;
            if (index != currentIndex) {
                packetEntry->mIsFragment = 1;
                if (mFragmentNextPos == 0)
                    index -= 4;
            } else {
                packetEntry->mIsFragment = 0;
            }
            packetEntry->mDataLen = index;
            mReliableOutgoingBytes += index;
            if (index == totalBytesSent) {
                mFragmentNextPos = 0;
                mLogicalPacketsQueued--;
                const LogicalPacket* queueItem = mLogicalPackets->PopLeft();
                queueItem->Release();
            } else {
                mFragmentNextPos += index;
            }
            mLogicalBytesQueued -= index;
            mReliableOutgoingId++;
            packetIndexArray++;
        }
    }

    mMaxxedOutCurrentWindow = 0;
    int minTimeValue = 0x927c0;
    if (packetIndexArray > 0) {
        totalBytesToSend = 0;
        PhysicalPacket** indexFill = resendList;
        currentIndex = mReliableOutgoingPendingId;
        while (1) {
            PhysicalPacket** fillSlot = indexFill;
            if (currentIndex >= mReliableOutgoingId)
                break;
            PhysicalPacket* entry = &mPhysicalPackets[currentIndex % mConfig.maxOutstandingPackets];
            if (entry->mDataPtr != 0) {
                unsigned int age = (unsigned int)(
                    (currentTime - entry->mLastTimeStamp > 2000000000i64)
                        ? 2000000000i64
                        : (currentTime - entry->mLastTimeStamp));
                if ((int)age < entry->mResendDelay &&
                    entry->mLastTimeStamp >= mLastTimeStampAcknowledged) {
                    totalBytesSent = entry->mResendDelay - age;
                    totalBytesToSend += entry->mDataLen;
                    int* sel = &totalBytesSent;
                    if (totalBytesSent >= minTimeValue)
                        sel = &minTimeValue;
                    minTimeValue = *sel;
                } else if (indexFill < (PhysicalPacket**)packetHeader) {
                    *fillSlot = entry;
                    indexFill++;
                }
            }
            currentIndex++;
        }
        totalBytesSent = 0;
        PhysicalPacket** iter = resendList;
        int* psel = &mCongestionWindowSize;
        if (mCongestionWindowSize >= mConfig.maxOutstandingBytes)
            psel = &mConfig.maxOutstandingBytes;
        currentIndex = *psel;
        {
            while (iter < indexFill) {
                if (totalBytesToSend >= currentIndex)
                    goto LAB_959;
                PhysicalPacket* packetEntry = *iter;
                packetHeader[0] = 0;
                iter++;
                unsigned char* bufferPtr = packetHeader + 4;
                int hdrFlags = (packetEntry->mIsFragment != 0) ? 13 : 9;
                packetHeader[1] = (char)hdrFlags + (char)mChannelNumber;
                unsigned short seqWord = (unsigned short)packetEntry->mReliableId;
                packetHeader[2] = (char)(seqWord >> 8);
                packetHeader[3] = (char)seqWord;
                if (packetEntry->mIsFragment != 0) {
                    int v = (int)packetEntry->mParent->GetDataPtr();
                    if ((int)packetEntry->mDataPtr == v) {   // the first fragment carries the total length
                        int packetType = packetEntry->mParent->GetDataLen();
                        int n = UdpLibrary::UdpMisc::PutValue32(packetHeader + 4, packetType);
                        bufferPtr = packetHeader + 4 + n;
                    }
                }
                mUdpConnection->BufferedSend(packetHeader, (int)(bufferPtr - packetHeader), (unsigned char*)packetEntry->mDataPtr, packetEntry->mDataLen); // 0x00553d39
                if (packetEntry->mFirstTimeStamp == 0) {
                    packetEntry->mFirstTimeStamp = currentTime;
                } else {
                    UdpConnection* con = mUdpConnection;
                    currentIndex = con->mUdpManager->mParams.oldestUnacknowledgedTimeout;
                    if (currentIndex > 0) {
                        unsigned int age = (unsigned int)(
                            (currentTime - packetEntry->mFirstTimeStamp > 2000000000i64)
                                ? 2000000000i64
                                : (currentTime - packetEntry->mFirstTimeStamp));
                        if ((int)age > currentIndex) {
                            mUdpConnection->InternalDisconnect(0, 1, UdpConnection::cDisconnectReasonUnacknowledgedTimeout);   // 0x005524e1
                            return 0;
                        }
                    }
                    __int64* statsCounter;
                    if (packetEntry->mLastTimeStamp < mLastTimeStampAcknowledged) {   // a later packet was acked: accelerated resend
                        int hv = mCongestionWindowSize / 2;
                        mCongestionWindowSize = hv;
                        mCongestionSlowStartThreshhold = hv;
                        int* p = &mCongestionWindowSize;
                        if (hv >= mConfig.maxOutstandingBytes)
                            p = &mConfig.maxOutstandingBytes;
                        currentIndex = *p;
                        mStatResentPacketsAccelerated++;
                        con->mResentPacketsAccelerated += 1;
                        statsCounter = &mUdpConnection->mUdpManager->mResentPacketsAccelerated;
                    } else {   // timed out
                        int tmpA = totalBytesToSend / 2;
                        int tmpB;
                        currentIndex = mMaxDataBytes * 2;
                        int* p = (currentIndex < tmpA) ? &tmpA : &currentIndex;
                        mCongestionSlowStartThreshhold = *p;
                        tmpA = 0x111c;
                        tmpB = mMaxDataBytes * 4;
                        currentIndex = mMaxDataBytes * 2;
                        p = (currentIndex < tmpA) ? &tmpA : &currentIndex;
                        if (*p >= tmpB)
                            p = &tmpB;
                        index = *p;
                        mCongestionWindowSize = index;
                        p = &mCongestionWindowSize;
                        if (mCongestionWindowSize >= mConfig.maxOutstandingBytes)
                            p = &mConfig.maxOutstandingBytes;
                        currentIndex = *p;
                        mAveragePingTime += 100;
                        int* p4 = &mAveragePingTime;
                        tmpB = 0x1388;
                        int* p5 = (*p4 < tmpB) ? p4 : &tmpB;
                        int sv = *p5;
                        mStatResentPacketsTimedOut++;
                        *p4 = sv;
                        con->mResentPacketsTimedOut += 1;
                        statsCounter = &mUdpConnection->mUdpManager->mResentPacketsTimedOut;
                    }
                    *statsCounter += 1;
                }
                packetEntry->mLastTimeStamp = currentTime;
                int* lp = &packetEntry->mResendDelay;
                packetEntry->mResendDelay = (mAveragePingTime * mConfig.resendDelayPercent) / 100 + mConfig.resendDelayAdjust;
                int t1388b = 0x1388;
                int* delayPtr = (*lp < t1388b) ? lp : &t1388b;
                packetEntry->mResendDelay = *delayPtr;
                lp = (*lp < minTimeValue) ? lp : &minTimeValue;
                minTimeValue = *lp;
                totalBytesToSend += packetEntry->mDataLen;
                mTrickleLastSend = currentTime;
                totalBytesSent += packetEntry->mDataLen;
                if (!(mConfig.trickleSize == 0 || totalBytesSent < mConfig.trickleSize))
                    break;
            }
        }
        if (totalBytesToSend >= currentIndex) {
LAB_959:
            mMaxxedOutCurrentWindow = 1;
        }
    } else {
        mCongestionWindowSize = mCongestionWindowStart;
        mCongestionSlowStartThreshhold = mCongestionWindowLargest;
    }

    __int64 dt = currentTime - mTrickleLastSend;
    unsigned int age = (unsigned int)((dt > 2000000000i64) ? 2000000000i64 : dt);
    int rem = mConfig.trickleRate - age;
    int* p = &minTimeValue;
    if (rem >= minTimeValue)
        p = &rem;
    return *p;
}
