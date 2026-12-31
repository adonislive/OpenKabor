#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include <stdlib.h>  // rand (the real C runtime header)
#include "UdpMisc.h"
// 0x00551bd6 UdpManager::ActualReceive (Mac, 2003; our earlier name UdpManager_ReceiveUdpPacket)

extern "C" int __stdcall recvfrom(unsigned int s, char* buf, int len, int flags, void* from, int* fromlen);   // 0x0056cfc6 _recvfrom@24 (library_names.h:156; WSOCK32 linker stub)
extern "C" unsigned short __stdcall ntohs(unsigned short);   // 0x0056cf66 _ntohs@4 (library_names.h:140; WSOCK32 linker stub)
extern "C" int __stdcall WSAGetLastError();   // 0x0056cfc0 _WSAGetLastError@0 (library_names.h:155; WSOCK32 linker stub)

#include "UdpIpAddress.h"   // UdpLibrary::UdpIpAddress, ctor 0x005511e1

// label: Winsock's sockaddr_in, declared here because the build declares its Win32 / Winsock calls itself (library_names.h) and
// includes no <windows.h>; <winsock.h> brings <windows.h> in (measured on ActualSendHelper: the same code, plus a
// uuid.lib defaultlib in the object).
struct SockAddr {   // Winsock's sockaddr_in
    short sa_family;       // 0x00
    unsigned short port;   // 0x02  (sa_data[0..1])
    int addr;              // 0x04  (sa_data[2..5])
    char pad[8];           // 0x08..0x0f
};

#include "UdpManager.h"
// 0x00551bd6
UdpLibrary::UdpManager::PacketHistoryEntry* UdpLibrary::UdpManager::ActualReceive()
{
    int bytesReceived;
    int idx;
    PacketHistoryEntry* packetBuffer;
    SockAddr senderAddr;
    int addrLen;

    if (mParams.simulateIncomingByteRate > 0) {
        if (UdpLibrary::UdpMisc::Clock() < mSimulateNextIncomingTime)
            return 0;
    }

    addrLen = 0x10;
    idx = mPacketHistoryPosition;
    bytesReceived = recvfrom(mUdpSocket, (char*)mPacketHistory[idx]->mBuffer, mParams.maxRawPacketSize, 0, &senderAddr, &addrLen);   // 0x0056cfc6

    if (bytesReceived != -1) {
        if (mParams.simulateIncomingLossPercent > 0) {
            if (rand() % 100 < mParams.simulateIncomingLossPercent)  // 0x005c71c0
                goto zero;
        }
        if (mParams.simulateIncomingByteRate > 0) {
            mSimulateNextIncomingTime = UdpLibrary::UdpMisc::Clock() + (__int64)((bytesReceived * 1000) / mParams.simulateIncomingByteRate);
        }
        mLastReceiveTime = UdpLibrary::UdpMisc::Clock();
        mPacketHistory[idx]->mLen = bytesReceived;
        mPacketHistory[idx]->mIp.mIp = UdpLibrary::UdpIpAddress(senderAddr.addr).mIp;
        mPacketHistory[idx]->mPort = (unsigned int)ntohs(senderAddr.port);   // 0x0056cf66
        mPacketHistoryPosition = (mPacketHistoryPosition + 1) % mParams.packetHistoryMax;
        mBytesReceived += bytesReceived;
        mPacketsReceived += 1;
    } else {
        if (WSAGetLastError() == 0x2746) {   // 0x0056cfc0: WSAECONNRESET, the ICMP port unreachable
            UdpLibrary::UdpIpAddress ipAddress(senderAddr.addr);
            unsigned short p = ntohs(senderAddr.port);   // 0x0056cf66
            UdpConnection* conn = AddressGetConnection(ipAddress, p);   // 0x0055209d
            if (conn != 0) {
                conn->mRefCount++;
                conn->PortUnreachable();
                conn->Release(); // 0x0049cc96
            }
            mLastReceiveTime = UdpLibrary::UdpMisc::Clock();
            mPacketHistory[idx]->mLen = 0;
            mPacketHistory[idx]->mIp.mIp = UdpLibrary::UdpIpAddress(senderAddr.addr).mIp;
            mPacketHistory[idx]->mPort = (unsigned int)ntohs(senderAddr.port);   // 0x0056cf66
            mPacketHistoryPosition = (mPacketHistoryPosition + 1) % mParams.packetHistoryMax;
        } else {
            goto zero;
        }
    }

    packetBuffer = mPacketHistory[idx];
    return packetBuffer;

zero:
    packetBuffer = 0;
    return packetBuffer;
}
