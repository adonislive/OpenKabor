#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "PointerDeque.h"   // UdpLibrary::PointerDeque (UDP)
#include "LogicalPacket.h"   // UdpLibrary::LogicalPacket (UDP)
namespace UdpLibrary { class LogicalPacket; }
// 0x005544b0 UdpReliableChannel::Send

// 0x005544b0
void UdpLibrary::UdpReliableChannel::Send(const LogicalPacket* packet)
{
    packet->AddRef();
    mLogicalPackets->PushRight(packet); // 0x00555693
    mLogicalPacketsQueued++;
    mLogicalBytesQueued += packet->GetDataLen();
    if (mConfig.processOnSend)
        GiveTime();
    mUdpConnection->ScheduleTimeNow();
}
