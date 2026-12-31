#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x0055286d UdpConnection::PingStatReset (2003; our earlier name resetObjectState)
// member function (ECX=this), 0 stack args, RET
// 0x0055286d
void UdpLibrary::UdpConnection::PingStatReset()
{
    mLastClockSyncTime = 0;
    mSyncStatMasterFixupTime = 0;
    mSyncStatMasterRoundTime = 0;
    mSyncStatLow = 0;
    mSyncStatHigh = 0;
    mSyncStatLast = 0;
    mSyncStatTotal = 0;
    mSyncStatCount = 0;
    mAveragePingTime = 0;
    mHighPingTime = 0;
    mLowPingTime = 0;
    mLastPingTime = 0;
    mMasterPingTime = 0;
}
