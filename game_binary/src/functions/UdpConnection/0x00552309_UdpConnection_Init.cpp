#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include <string.h>  // memset (the real C runtime header)
#include "UdpMisc.h"
// 0x00552309 UdpConnection::Init: the fields both ctors share, then AddConnection

// 0x00552309
void UdpLibrary::UdpConnection::Init(UdpManager* udpManager, int destIp, int destPort)
{
    int zero = 0;
    int size = 0xa0;

    mRefCount = 1;
    mUdpManager = udpManager;
    mIp.mIp = destIp;
    mPort = destPort;
    mFlaggedPortUnreachable = 0;
    mLastSendTime = 0;
    mLastPortAliveTime = 0;
    mLastReceiveTime = UdpLibrary::UdpMisc::Clock() /* 0x00555184 */;
    mLastClockSyncTime = 0;
    mDataHoldTime = 0;
    mGettingTime = 0;
    mHandler = 0;
    mNoDataTimeout = mUdpManager->mParams.noDataTimeout;
    mKeepAliveDelay = mUdpManager->mParams.keepAliveDelay;

    char* p = (char*)::operator new(mUdpManager->mParams.maxRawPacketSize);  // 0x005c675d
    mMultiBufferData = p;
    mMultiBufferPtr = p;

    mDisconnectPendingNextConnection = 0;
    mNextConnection = 0;
    mPrevConnection = 0;
    mEncryptXorBuffer = 0;
    mEncryptExpansionBytes = 0;
    mOrderedCountOutgoing = 0;
    mOrderedCountOutgoing2 = 0;
    mOrderedStampLast = 0;
    mOrderedStampLast2 = 0;
    mDisconnectReason = cDisconnectReasonNone;

    mConnectionCreateTime = UdpLibrary::UdpMisc::Clock() /* 0x00555184 */;

    mSimulateQueueBytes = 0;
    mPassThroughData = 0;
    mLastSendBin = 0;
    mLastReceiveBin = 0;
    mOutgoingBytesLastSecond = 0;
    mIncomingBytesLastSecond = 0;

    ::memset(mSendBin, zero, size);  // 0x005c6810
    ::memset(mReceiveBin, zero, size);  // 0x005c6810

    PingStatReset();

    mSyncTimeDelta = 0;
    ::memset(mChannel, zero, 0x10);  // 0x005c6810
    ::memset(&mTotalBytesSent, zero, (char*)&mConnectionCreateTime - (char*)&mTotalBytesSent);  // 0x005c6810: the statistics, mTotalBytesSent to mPercentReceivedSuccess (0xa8 bytes)

    mUdpManager->AddConnection(this);
}
