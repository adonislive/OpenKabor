#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"
// 0x00551ddc UdpManager::ActualSend (Mac, 2003; our earlier name queueUdpPacket)
// SEH frame from new SimulateQueueEntry(...)

// 0x00551ddc
void UdpLibrary::UdpManager::ActualSend(const unsigned char* data, int packetSize, UdpIpAddress ipAddress, int port)
{
    mLastSendTime = UdpLibrary::UdpMisc::Clock();
    mBytesSent += packetSize;
    mPacketsSent += 1;
    if (mParams.simulateOutgoingByteRate != 0) {
        UdpConnection* conn = AddressGetConnection(ipAddress, port);   // 0x0055209d
        if (conn != 0 && mParams.simulateDestinationOverloadLevel > 0 && conn->mSimulateQueueBytes + packetSize > mParams.simulateDestinationOverloadLevel)
            return;
        if (mParams.simulateOutgoingOverloadLevel > 0 && mSimulateQueueBytes + packetSize > mParams.simulateOutgoingOverloadLevel)
            return;
        if (conn != 0)
            conn->mSimulateQueueBytes += packetSize;
        mSimulateQueueBytes += packetSize;
        SimulateQueueEntry* entry = new SimulateQueueEntry(data, packetSize, ipAddress, port);
        if (mSimulateQueueStart != 0)
            mSimulateQueueEnd->mNext = entry;
        else
            mSimulateQueueStart = entry;
        mSimulateQueueEnd = entry;
        entry->mNext = 0;
    } else {
        ActualSendHelper(data, packetSize, ipAddress, port);   // 0x00551ed8
    }
}
