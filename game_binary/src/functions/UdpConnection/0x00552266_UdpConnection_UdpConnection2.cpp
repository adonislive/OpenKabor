#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)
#include <stdlib.h>  // rand (the real C runtime header)
// 0x00552266 UdpConnection::UdpConnection: the incoming connection, made from a connect request (a PacketHistoryEntry) (Mac, 2003)
#include "UdpIpAddress.h"   // UdpLibrary::UdpIpAddress, ctor 0x005511e1
// 0x00552266
UdpLibrary::UdpConnection::UdpConnection(UdpLibrary::UdpManager* param1, const UdpLibrary::UdpManager::PacketHistoryEntry* e)
{
    // (UDP: the base PriorityQueueMember / member mIp are built by the compiler from the class layout)
    Init(param1, e->mIp.mIp, e->mPort); // 0x00552309
    mStatus = 1;   // connected
    int j = 0;
    do {
        mEncryptMethod[j] = mUdpManager->mParams.encryptMethod[j];
        j++;
    } while (j < 2);
    mCrcBytes = mUdpManager->mParams.crcBytes;
    mMaxRawPacketSize = mUdpManager->mParams.maxRawPacketSize;
    mEncryptCode = (rand() << 16) | rand();  // 0x005c71c0
    SetupEncryptModel(); // 0x005540b7
    mConnectCode = UdpLibrary::UdpMisc::GetValue32(e->mBuffer + 6);
    ProcessRawPacket(e); // 0x005528ca
    GiveTime();
}
