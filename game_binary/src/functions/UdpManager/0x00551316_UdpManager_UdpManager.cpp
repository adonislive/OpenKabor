#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "HashTable.h"   // UdpLibrary::HashTable (UDP)
#include "PriorityQueue.h"   // UdpLibrary::PriorityQueue (UDP)
#include "UdpManager.h"
// 0x00551316 UdpManager::UdpManager (Mac, 2003; our earlier name NetworkConnection_InitializeNetworkConnection)
// member function (RET 4), this=EBX (/Os), 3 callee-saved EBX/ESI/EDI
// __EH_prolog cookie 0x5db604; 4 SEH states for 4 new-expressions

#pragma optimize("s", on)

extern "C" int __stdcall  WSAStartup(int v, void* d);   // 0x0056cfa2 _WSAStartup@8 (library_names.h:150; WSOCK32 linker stub; this file's types kept)
extern "C" int __stdcall  socket(int af, int t, int p);   // 0x0056cf9c _socket@12 (library_names.h:149; WSOCK32 linker stub; this file's types kept)
extern "C" int __stdcall  ioctlsocket(int s, long cmd, unsigned long* arg);   // 0x0056cf96 _ioctlsocket@12 (library_names.h:148; WSOCK32 linker stub; this file's types kept)
extern "C" int __stdcall  setsockopt(int s, int lvl, int o, const char* v, int n);   // 0x0056cf90 _setsockopt@20 (library_names.h:147; WSOCK32 linker stub; this file's types kept)
extern "C" int __stdcall  getsockopt(int s, int lvl, int o, char* v, int* n);   // 0x0056cf8a _getsockopt@20 (library_names.h:146; WSOCK32 linker stub; this file's types kept)
extern "C" unsigned short __stdcall htons(unsigned short);   // 0x0056cf84 _htons@4 (library_names.h:145; WSOCK32 linker stub)
extern "C" unsigned long  __stdcall htonl(unsigned long);   // 0x0056cf7e _htonl@4 (library_names.h:144; WSOCK32 linker stub)
extern "C" unsigned long  __stdcall inet_addr(const char*);   // 0x0056cf78 _inet_addr@4 (library_names.h:143; WSOCK32 linker stub)
extern "C" int __stdcall  bind(int s, const void* sa, int n);   // 0x0056cf72 _bind@12 (library_names.h:142; WSOCK32 linker stub; this file's types kept)

#include "PooledLogicalPacket.h"

// label: Winsock's sockaddr_in, declared here because the build declares its Win32 / Winsock calls itself (library_names.h) and
// includes no <windows.h>; <winsock.h> brings <windows.h> in (measured on ActualSendHelper: the same code, plus a
// uuid.lib defaultlib in the object).
struct sockaddr_in_x {
    short          sin_family;
    unsigned short sin_port;
    unsigned long  sin_addr;
    char           sin_zero[8];
};

// label: Winsock's WSADATA (0x190 bytes; only its address is passed), declared here because the build declares its Win32 / Winsock calls itself (library_names.h) and
// includes no <windows.h>; <winsock.h> brings <windows.h> in (measured on ActualSendHelper: the same code, plus a
// uuid.lib defaultlib in the object).
struct WSADATA_x { char buf[0x190]; };

template <class T> inline const T& my_min(const T& a, const T& b) { return b < a ? b : a; }
template <class T> inline const T& my_max(const T& a, const T& b) { return a > b ? a : b; }

// 0x00551316
UdpLibrary::UdpManager::UdpManager(const UdpLibrary::UdpManager::Params* p1)
{
    // (UDP: mParams is built by the compiler as the first member -- Params::Params 0x005511ec)
    mRefCount = 1;
    mParams = *p1;

    mParams.maxDataHoldSize = my_min(mParams.maxDataHoldSize, mParams.maxRawPacketSize);
    int one = 1;
    mParams.packetHistoryMax = my_max(mParams.packetHistoryMax, one);
    mPacketHistoryPosition = 0;
    mPacketHistory = (PacketHistoryEntry**)::operator new(mParams.packetHistoryMax * 4);

    {
        int i = 0;
        if (mParams.packetHistoryMax > 0) {
            do {
                mPacketHistory[i] = new UdpLibrary::UdpManager::PacketHistoryEntry(mParams.maxRawPacketSize);
                ++i;
            } while (i < mParams.packetHistoryMax);
        }
    }

    ResetStats(); // 0x00551baa

    mLastReceiveTime = 0;
    mLastSendTime = 0;
    mLastEmptySocketBufferStamp = 0;
    mProcessingInducedLag = 0;
    mStartTtl = 0x20;
    mConnectionListCount = 0;
    mConnectionList = 0;
    mPoolCreated = 0;
    mPoolAvailable = 0;
    mPoolAvailableRoot = 0;
    mPoolCreatedRoot = 0;

    {
        int i = 0;
        while (i < mParams.pooledPacketInitial) {
            if (i >= mParams.pooledPacketMax) break;
            ++mPoolCreated;
            UdpLibrary::PooledLogicalPacket* ph = new UdpLibrary::PooledLogicalPacket(this, mParams.pooledPacketSize);  // 0x0055502a
            ph->mCreatedNext = mPoolCreatedRoot;
            mPoolCreatedRoot = ph;
            PoolReturn(ph); // 0x00551679
            ph->Release();   // 0x005550d6
            ++i;
        }
    }

    mSimulateQueueStart = 0;
    mSimulateQueueEnd = 0;
    mSimulateNextOutgoingTime = 0;
    mSimulateNextIncomingTime = 0;
    mSimulateQueueBytes = 0;
    mDisconnectPendingList = 0;

    if (mParams.avoidPriorityQueue) {
        mPriorityQueue = 0;
    } else {
        mPriorityQueue = new UdpLibrary::PriorityQueue<UdpLibrary::UdpConnection, __int64>(mParams.maxConnections);
    }

    mAddressHashTable = new UdpLibrary::HashTable<UdpLibrary::UdpConnection*>(mParams.hashTableSize);

    {
        int i;
        for (i = 0; i < 2; i++) {
            mSendCryptBuffer[i] = (char*)::operator new(mParams.maxRawPacketSize);
            mReceiveCryptBuffer[i] = (char*)::operator new(mParams.maxRawPacketSize);
        }
    }

    mErrorCondition = 0;

    WSADATA_x wsa;
    WSAStartup(0x101, &wsa);   // 0x0056cfa2

    int sock = socket(2, 2, 0);   // 0x0056cf9c
    mUdpSocket = sock;
    if (sock != -1) {
        unsigned long nb = 1;
        ioctlsocket(sock, 0x8004667e, &nb);   // 0x0056cf96: FIONBIO

        int optval = mParams.outgoingBufferSize;
        setsockopt(mUdpSocket, 0xffff, 0x1001, (char*)&optval, 4);   // 0x0056cf90: SO_SNDBUF

        optval = mParams.incomingBufferSize;
        setsockopt(mUdpSocket, 0xffff, 0x1002, (char*)&optval, 4);   // 0x0056cf90: SO_RCVBUF

        int optlen = 4;
        getsockopt(mUdpSocket, 0, 7, (char*)&mStartTtl, &optlen);   // 0x0056cf8a: IP_TTL

        sockaddr_in_x sa;
        sa.sin_family = 2;
        sa.sin_port = htons((unsigned short)mParams.port);   // 0x0056cf84
        sa.sin_addr = htonl(0);   // 0x0056cf7e
        if (mParams.bindIpAddress[0]) {
            unsigned long ip = inet_addr(mParams.bindIpAddress);   // 0x0056cf78
            if (ip != 0xffffffff)
                sa.sin_addr = htonl(ip);   // 0x0056cf7e
        }

        if (bind(mUdpSocket, &sa, 0x10) != 0)   // 0x0056cf72
            mErrorCondition = 2;   // could not bind
    } else {
        mErrorCondition = 1;   // could not allocate the socket
    }
}
