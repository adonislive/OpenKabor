#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x005511ec UdpManager::Params::Params: the defaults of UdpManager::Params (2003; our earlier name InitializeNetworkConnectionDefaults)

extern "C" void* __cdecl memset(void*, int, unsigned int);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);

#pragma intrinsic(memcpy)

// 0x005511ec
UdpLibrary::UdpManager::Params::Params()
{
    int zero = 0;
    handler = (UdpManagerHandler*)zero;
    outgoingBufferSize = 0x10000;
    incomingBufferSize = 0x10000;
    packetHistoryMax = 100;
    maxDataHoldTime = 0x32;
    maxDataHoldSize = 0x200;
    maxRawPacketSize = 0x200;
    hashTableSize = 100;
    avoidPriorityQueue = 0;
    clockSyncDelay = zero;
    crcBytes = zero;
    encryptMethod[0] = zero;
    encryptMethod[1] = zero;
    keepAliveDelay = zero;
    portAliveDelay = zero;
    noDataTimeout = zero;
    maxConnections = 10;
    port = zero;
    pooledPacketMax = 2000;
    pooledPacketSize = 0x100;
    pooledPacketInitial = zero;
    replyUnreachableConnection = 1;
    oldestUnacknowledgedTimeout = 90000;
    processIcmpErrors = 1;
    connectAttemptDelay = 1000;
    memset(bindIpAddress, 0, 0x20);
    userSuppliedEncryptExpansionBytes = zero;
    userSuppliedEncryptExpansionBytes2 = zero;
    simulateIncomingByteRate = zero;
    simulateIncomingLossPercent = zero;
    simulateOutgoingByteRate = zero;
    simulateOutgoingLossPercent = zero;
    simulateDestinationOverloadLevel = zero;
    simulateOutgoingOverloadLevel = zero;
    reliable[0].outOfOrder = 0;
    reliable[0].processOnSend = 0;
    reliable[0].fragmentSize = zero;
    reliable[0].trickleRate = zero;
    reliable[0].trickleSize = zero;
    reliable[0].maxInstandingPackets = 400;
    reliable[0].maxOutstandingBytes = 0x32000;
    reliable[0].maxOutstandingPackets = 400;
    reliable[0].resendDelayAdjust = 200;
    reliable[0].resendDelayPercent = 0x7d;
    int sectionCount = 3;
    ReliableConfig* destPtr = &reliable[1];   // reliable[1..3] = reliable[0]
    do {
        memcpy(destPtr, &reliable[0], 0x24);
        destPtr++;
    } while (--sectionCount != 0);
}
