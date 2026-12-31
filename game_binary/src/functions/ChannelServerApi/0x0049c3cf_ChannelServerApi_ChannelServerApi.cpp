#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "ChannelServerApi.h"   // data close-out: the ctor on the header class; the compiler stores ??_7ChannelServerApi@@6B@ (0x005e79e4)
// 0x0049c3cf ChannelServerApi_ChannelServerApi

#pragma optimize("s", on)

char* __cdecl strncpy_with_null_termination(char* dst, char* src, int maxLen);   // definer's C++ declaration (MMOBUGS ChannelServerApi::Strncpy) // 0x0049cdfb
extern "C" char* __cdecl strchr(const char* s, int c);
extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int n);

// 0x0049c3cf ChannelServerApi_ChannelServerApi
ChannelServerApi::ChannelServerApi(char* p1, int p2, char* p3, char* p4, void* p5, bool p6, bool p7)
{
    mLoginFlag = p7;
    mHandler = p5;
    mChannelCount = 0;
    mChannelList = 0;
    mBuddyCount = 0;
    mBuddyList = 0;
    mLoggedIn = 0;

    strncpy_with_null_termination(mUserName, p3, 0x30);   // 0x0049cdfb; strncpy_with_null_termination
    strncpy_with_null_termination(mMailKey, p4, 0x30);    // 0x0049cdfb; strncpy_with_null_termination

    mServerPrefix[0] = 0;
    mServerPrefixLen = 0;

    char* dot = strchr(mUserName, '.');
    if (dot != 0) {   // the world's short name, with its dot
        mServerPrefixLen = dot - mUserName + 1;
        memcpy(mServerPrefix, mUserName, mServerPrefixLen);
        mServerPrefix[mServerPrefixLen] = 0;
    }

    UdpLibrary::UdpManager::Params params;   // 0x005511ec

    params.clockSyncDelay = 0;
    params.crcBytes = 2;
    params.hashTableSize = 0xa;
    params.incomingBufferSize = 0x4000;
    params.keepAliveDelay = 0x39d0;
    if (p6 == 0) {
        params.keepAliveDelay = 0xabe0;
    }
    params.maxDataHoldSize = 0x100;
    params.pooledPacketSize = 0x100;
    params.portAliveDelay = 0;
    params.maxConnections = 3;
    params.maxDataHoldTime = 0x14;
    params.outgoingBufferSize = 0x4000;
    params.packetHistoryMax = 5;
    params.port = 0;
    params.pooledPacketMax = 0x64;
    params.reliable[0].maxInstandingPackets = 0x18;
    params.reliable[0].maxOutstandingBytes = 0x2710;
    params.reliable[0].maxOutstandingPackets = 0x18;
    params.reliable[0].processOnSend = 1;
    params.connectAttemptDelay = 0x1388;

    UdpLibrary::UdpManager* manager = new UdpLibrary::UdpManager(&params);
    mManager = manager;

    UdpLibrary::UdpConnection* conn = manager->EstablishConnection(p1, p2, 0x7530);   // 0x00551b06
    mConnection = conn;
    if (conn) {
        conn->mHandler = this;
    }

    mLoginSent = 0;
    mLastStatusCheckTime = 0;
}
