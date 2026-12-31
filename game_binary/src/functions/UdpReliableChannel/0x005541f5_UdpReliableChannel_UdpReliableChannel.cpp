// 0x005541f5 UdpReliableChannel::UdpReliableChannel: copies the manager's config for this channel, sizes the
// data per packet and the congestion window, and allocates the packet arrays and the logical-packet queue.
// The MIN/MAX selects are written as ternaries of addresses (int* p = (a < b) ? &a : &b; n = *p).
#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)

// UDP: the two element stand-ins (Element1, 0x30 B; Element2, 8 B, on a ReleaseBase with an
// inline dtor) are UdpReliableChannel::PhysicalPacket (ctor 0x00554f1e) and UdpReliableChannel::IncomingQueueEntry
// (ctor 0x00554f14); both dtors are 0x00554f24.
#include "UdpReliableChannel.h"

#include "PointerDeque.h"
// 0x005541f5
UdpLibrary::UdpReliableChannel::UdpReliableChannel(int p1, UdpConnection* p2, UdpManager::ReliableConfig* p3)
{
    mUdpConnection = p2;
    mChannelNumber = p1;
    mConfig = *p3;

    int fragmentSize = mConfig.fragmentSize;
    mAveragePingTime = 0x320;
    mTrickleLastSend = 0;

    if (fragmentSize == 0 || fragmentSize > mUdpConnection->mMaxRawPacketSize) {
        fragmentSize = mUdpConnection->mMaxRawPacketSize;
    }

    int* p60 = &mMaxDataBytes;
    mMaxDataBytes = fragmentSize - mUdpConnection->mEncryptExpansionBytes - mUdpConnection->mCrcBytes - 4;

    if (mConfig.trickleSize != 0) {
        int* pf = &mConfig.trickleSize;
        int* p_f10 = (*pf < *p60) ? pf : p60;
        *p60 = *p_f10;
    }

    fragmentSize = *p60;

    int hard_cap = 0x111c;
    mReliableIncomingId = 0;
    mReliableOutgoingId = 0;
    mReliableOutgoingPendingId = 0;
    mReliableOutgoingBytes = 0;
    mLogicalPacketsQueued = 0;
    mLogicalBytesQueued = 0;
    mStatDuplicatePacketsReceived = 0;
    mStatResentPacketsAccelerated = 0;
    mStatResentPacketsTimedOut = 0;
    int x2 = fragmentSize * 2;
    int x4 = fragmentSize * 4;
    int* p_chosen = (x2 < hard_cap) ? &hard_cap : &x2;
    p_chosen = (*p_chosen < x4) ? p_chosen : &x4;
    int chosen = *p_chosen;

    mCongestionWindowStart = chosen;
    mCongestionWindowSize = chosen;
    mCongestionWindowLargest = chosen;

    int cnt = mConfig.maxOutstandingPackets;
    int product = cnt * fragmentSize;
    int* p_product = (mConfig.maxOutstandingBytes < product) ? &mConfig.maxOutstandingBytes : &product;
    int product_result = *p_product;

    mMaxxedOutCurrentWindow = 0;
    mCongestionSlowStartThreshhold = product_result;
    mBigDataLen = 0;
    mBigDataTargetLen = 0;
    mBigDataPtr = 0;
    mFragmentNextPos = 0;
    mLastTimeStampAcknowledged = 0;

    mPhysicalPackets = new UdpLibrary::UdpReliableChannel::PhysicalPacket[cnt];   // ctor 0x00554f1e, dtor 0x00554f24

    mReliableIncoming = new UdpLibrary::UdpReliableChannel::IncomingQueueEntry[mConfig.maxInstandingPackets];   // ctor 0x00554f14, dtor 0x00554f24

    mLogicalPackets = new PointerDeque<const LogicalPacket>;   // inline ctor (PointerDeque.h)
}
