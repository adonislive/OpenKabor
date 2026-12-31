#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"

// 0x00553a60 UdpConnection::RawSend

// 0x00553a60
void UdpLibrary::UdpConnection::RawSend(const unsigned char* data, int size)
{
    mUdpManager->ActualSend(data, size, mIp, mPort);   // 0x00551ddc
    mTotalPacketsSent++;
    mTotalBytesSent += size;
    mLastSendTime = UdpLibrary::UdpMisc::Clock();
    mLastPortAliveTime = mLastSendTime;
    mLastSendBin = ExpireSendBin(); // 0x00553ae1
    int bucket = mLastSendBin % 40;
    mSendBin[bucket] += size;
    mOutgoingBytesLastSecond += size;
    ScheduleTimeNow();
}
