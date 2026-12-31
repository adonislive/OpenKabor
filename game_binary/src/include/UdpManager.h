// UdpManager.h -- shared class header. UdpLibrary::UdpManager and its nested classes.
// UDP: in namespace UdpLibrary; every member named by body correspondence with the 2003
// UdpLibrary source. Parameter types are the 2003 source's. mParams at +0 is
// default-constructed (Params::Params 0x005511ec, the ctor's first call), then copied from the argument
// (TAKP's Params is 308 bytes). `new 0x258`.
// Fields (UDP cosmetic pass): our code gives each one's job; the names are the 2003 library's
// where our code does the same thing with the field (Params and ReliableConfig keep 2003's names without the m).
#ifndef UDPMANAGER_H
#define UDPMANAGER_H

#include "UdpIpAddress.h"

namespace UdpLibrary {

class UdpConnection;
class PooledLogicalPacket;
class LogicalPacket;
template<class T, class P> class PriorityQueue;
template<class T> class HashTable;

// The manager's handler (2003 UdpHandler.hpp): ProcessRawPacket calls slot 0 for a new connection request. Nothing in TAKP
// sets one (Params::handler stays 0), so only the slot our code calls is declared.
class UdpManagerHandler {
public:
    virtual void OnConnectRequest(UdpConnection* con);     // slot 0
};

class UdpManager {
public:
    // One reliable channel's settings: Params holds four, and each UdpReliableChannel starts with a copy (0x24 bytes).
    class ReliableConfig {
    public:
        int  maxOutstandingBytes;               // +0x00  ctor 0x32000; the channel sends up to the lower of it and its window
        int  maxOutstandingPackets;             // +0x04  ctor 400; the size of the channel's PhysicalPacket array
        int  maxInstandingPackets;              // +0x08  ctor 400; the size of the IncomingQueueEntry array; ReliablePacket's modulus
        int  fragmentSize;                      // +0x0C  ctor 0; the channel uses the connection's size when it is 0 or larger
        int  trickleSize;                       // +0x10  ctor 0; when set it caps the channel's data bytes and each GiveTime's sends
        int  trickleRate;                       // +0x14  ctor 0; GiveTime returns the time left when called sooner
        int  resendDelayAdjust;                 // +0x18  ctor 200; a packet's resend delay = ping * resendDelayPercent / 100 + this
        int  resendDelayPercent;                // +0x1C  ctor 125; the same line in UdpReliableChannel::GiveTime
        char outOfOrder;                        // +0x20  ctor 0; ReliablePacket processes a packet at once when set
        char processOnSend;                     // +0x21  ctor 0; Send calls GiveTime when set (ChannelServerApi sets it on [0])
    };                                          // 0x24 bytes

    class Params {
    public:
        Params();                                                                   // 0x005511ec
        UdpManagerHandler* handler;             // +0x00  ctor 0; ProcessRawPacket calls OnConnectRequest for a new connection
        int   maxConnections;                   // +0x04  ctor 10; the priority queue's size; ProcessRawPacket refuses more
        int   port;                             // +0x08  ctor 0; sin_port for bind
        int   outgoingBufferSize;               // +0x0C  ctor 0x10000; setsockopt SO_SNDBUF
        int   incomingBufferSize;               // +0x10  ctor 0x10000; setsockopt SO_RCVBUF
        int   packetHistoryMax;                 // +0x14  ctor 100; the history entries the ctor allocates; ActualReceive wraps at it
        int   keepAliveDelay;                   // +0x18  ctor 0; copied to each connection (packet type 6 after this long without a send)
        int   portAliveDelay;                   // +0x1C  ctor 0; InternalGiveTime calls SendPortAlive after this long
        char  replyUnreachableConnection;       // +0x20  ctor 1; ProcessRawPacket answers an unknown address with type 0x1D
        int   noDataTimeout;                    // +0x24  ctor 0; copied to each connection
        int   oldestUnacknowledgedTimeout;      // +0x28  ctor 90000; UdpReliableChannel::GiveTime disconnects (reason 8) past it
        int   maxDataHoldTime;                  // +0x2C  ctor 0x32; InternalGiveTime flushes the multi-buffer after it
        int   maxDataHoldSize;                  // +0x30  ctor 0x200, clamped to maxRawPacketSize; BufferedSend flushes at it
        int   maxRawPacketSize;                 // +0x34  ctor 0x200; the recvfrom length and the packet buffers' size
        int   hashTableSize;                    // +0x38  ctor 100; the address hash table's size
        char  avoidPriorityQueue;               // +0x3C  ctor 0; when set the ctor builds no queue and GiveTime walks the list
        int   clockSyncDelay;                   // +0x40  ctor 0; InternalGiveTime sends the timing packet after it
        int   pooledPacketMax;                  // +0x44  ctor 2000; CreatePacket stops creating at it
        int   pooledPacketInitial;              // +0x48  ctor 0; the ctor's loop creates this many
        int   pooledPacketSize;                 // +0x4C  ctor 0x100; CreatePacket's size limit and each pooled buffer
        char  processIcmpErrors;                // +0x50  ctor 1; PortUnreachable tests it
        int   connectAttemptDelay;              // +0x54  ctor 1000; InternalGiveTime resends packet type 1 after it while negotiating
        char  bindIpAddress[0x20];              // +0x58  ctor memset; inet_addr for bind when not empty
        ReliableConfig reliable[4];             // +0x78  the ctor fills [0] and copies it to the other three; one per reliable channel
        int   userSuppliedEncryptExpansionBytes;    // +0x108  ctor 0; SetupEncryptModel adds it for method 1
        int   userSuppliedEncryptExpansionBytes2;   // +0x10C  ctor 0; SetupEncryptModel adds it for method 2
        int   simulateOutgoingLossPercent;      // +0x110  ctor 0; ActualSendHelper drops rand() % 100 below it
        int   simulateIncomingLossPercent;      // +0x114  ctor 0; ActualReceive drops rand() % 100 below it
        int   simulateIncomingByteRate;         // +0x118  ctor 0; ActualReceive spaces reads by it
        int   simulateOutgoingByteRate;         // +0x11C  ctor 0; ActualSend queues and GiveTime spaces sends by it
        int   simulateOutgoingOverloadLevel;    // +0x120  ctor 0; ActualSend drops past it, across all connections
        int   simulateDestinationOverloadLevel; // +0x124  ctor 0; ActualSend drops past it, per connection
        int   crcBytes;                         // +0x128  ctor 0; copied to the connection; PhysicalSend switches on it
        int   encryptMethod[2];                 // +0x12C  ctor 0; copied to the connection
    };                                                                              // 0x134 bytes

    class PacketHistoryEntry {
    public:
        PacketHistoryEntry(int maxRawPacketSize);                                   // 0x005521e2
        ~PacketHistoryEntry();                                                      // 0x00552209
        unsigned char* mBuffer;                                                     // +0x00
        UdpIpAddress   mIp;                                                         // +0x04
        int            mPort;                                                       // +0x08
        int            mLen;                                                        // +0x0c
    };                                                                              // 0x10 bytes

    class SimulateQueueEntry {
    public:
        SimulateQueueEntry(const unsigned char* data, int dataLen, UdpIpAddress ip, int port);   // 0x0055513d
        ~SimulateQueueEntry();                                                      // 0x00552209 (the same code as ~PacketHistoryEntry; eqgame keeps one copy)
        unsigned char* mData;                                                       // +0x00
        int            mDataLen;                                                    // +0x04
        UdpIpAddress   mIp;                                                         // +0x08
        int            mPort;                                                       // +0x0c
        SimulateQueueEntry* mNext;                                                  // +0x10
    };                                                                              // 0x14 bytes

    UdpManager(const Params* params);                                               // 0x00551316
    ~UdpManager();                                                                  // 0x005516a3
    void Release();                                                                 // 0x0049cb15 (2003 inline; out of line in the game's network code)
    void PoolReturn(PooledLogicalPacket* packet);                                   // 0x00551679
    void ProcessDisconnectPending();                                                // 0x005517cb
    void RemoveConnection(UdpConnection* con);                                      // 0x005517f9
    void AddConnection(UdpConnection* con);                                         // 0x0055187d
    bool GiveTime(int maxPollingTime, bool giveConnectionsTime);                    // 0x005518d3
    void ProcessIcmpErrors();                                                       // 0x0043777e (empty on WIN32 in the 2003 source; eqgame folds it into the game's empty 0x0043777e)
    UdpConnection* EstablishConnection(const char* serverAddress, int serverPort, int timeout);   // 0x00551b06
    void KeepUntilDisconnected(UdpConnection* con);                                 // 0x00551b93
    void ResetStats();                                                              // 0x00551baa
    PacketHistoryEntry* ActualReceive();                                            // 0x00551bd6
    void ActualSend(const unsigned char* data, int dataLen, UdpIpAddress ip, int port);         // 0x00551ddc
    void ActualSendHelper(const unsigned char* data, int dataLen, UdpIpAddress ip, int port);   // 0x00551ed8
    void SendPortAlive(UdpIpAddress ip, int port);                                  // 0x00551f37
    void ProcessRawPacket(const PacketHistoryEntry* e);                             // 0x00551f93
    UdpConnection* AddressGetConnection(UdpIpAddress ip, int port) const;          // 0x0055209d
    LogicalPacket* CreatePacket(const void* data, int dataLen, const void* data2, int dataLen2);   // 0x00552101

    Params mParams;                                         // +0x000  copied from the ctor's argument
    PacketHistoryEntry** mPacketHistory;                    // +0x134  the ctor allocates packetHistoryMax entries; ActualReceive fills them
    int   mPacketHistoryPosition;                           // +0x138  ActualReceive: (it + 1) % packetHistoryMax
    UdpConnection* mConnectionList;                         // +0x13C  AddConnection pushes; GiveTime walks it through mNextConnection
    int   mConnectionListCount;                             // +0x140  ProcessRawPacket compares it with maxConnections
    UdpConnection* mDisconnectPendingList;                  // +0x144  KeepUntilDisconnected pushes; ProcessDisconnectPending releases those at status 2
    PriorityQueue<UdpConnection, __int64>* mPriorityQueue;  // +0x148  the ctor's new (none with avoidPriorityQueue); GiveTime
    HashTable<UdpConnection*>* mAddressHashTable;           // +0x14C  the ctor's new; AddressGetConnection
    int   mUdpSocket;                                       // +0x150  socket(), recvfrom, sendto, setsockopt
                                                            // +0x154  alignment gap before the __int64
    __int64 mLastReceiveTime;                               // +0x158  ActualReceive stores Clock()
    __int64 mLastSendTime;                                  // +0x160  ActualSend stores Clock()
    __int64 mLastEmptySocketBufferStamp;                    // +0x168  GiveTime stores Clock() once the socket is empty
    int   mProcessingInducedLag;                            // +0x170  GiveTime: the time since mLastEmptySocketBufferStamp, capped; ProcessCookedPacket skips the timing reply above 1000
    int   mStartTtl;                                        // +0x174  ctor 0x20, then getsockopt IP_TTL; SendPortAlive sets 5 for one send and restores it
    int   mErrorCondition;                                  // +0x178  ctor 0; 1 when socket() fails, 2 when bind fails
                                                            // +0x17C  alignment gap before the __int64
    __int64 mBytesSent;                                     // +0x180  ActualSend adds the size (ResetStats clears 0x88 bytes from here)
    __int64 mPacketsSent;                                   // +0x188  ActualSend adds 1
    __int64 mBytesReceived;                                 // +0x190  ActualReceive adds the size
    __int64 mPacketsReceived;                               // +0x198  ActualReceive adds 1
    __int64 mConnectionRequests;                            // +0x1A0  only ResetStats' clear (+0x180..+0x207) reaches it; 2003 has this name in this slot and never writes it either
    __int64 mCrcRejectedPackets;                            // +0x1A8  ProcessRawPacket adds 1 on a CRC mismatch
    __int64 mOrderRejectedPackets;                          // +0x1B0  ProcessCookedPacket adds 1
    __int64 mDuplicatePacketsReceived;                      // +0x1B8  ReliablePacket adds 1
    __int64 mResentPacketsAccelerated;                      // +0x1C0  UdpReliableChannel::GiveTime adds 1 when a later packet was already acked
    __int64 mResentPacketsTimedOut;                         // +0x1C8  UdpReliableChannel::GiveTime adds 1 on a timeout
    __int64 mPriorityQueueProcessed;                        // +0x1D0  GiveTime adds the count it processed
    __int64 mPriorityQueuePossible;                         // +0x1D8  GiveTime adds mConnectionListCount
    __int64 mApplicationPacketsSent;                        // +0x1E0  UdpConnection::Send adds 1
    __int64 mApplicationPacketsReceived;                    // +0x1E8  CallbackRoutePacket adds 1
    __int64 mIterations;                                    // +0x1F0  GiveTime adds 1
    int   Unknown1F8[4];                                    // +0x1F8  unknown: only ResetStats' clear reaches it; no reader or writer found
    __int64 mManagerStatsResetTime;                         // +0x208  ResetStats stores Clock()
    char* mSendCryptBuffer[2];                              // +0x210  the ctor allocates maxRawPacketSize bytes each; PhysicalSend encrypts into them
    char* mReceiveCryptBuffer[2];                           // +0x218  the same; ProcessRawPacket decrypts into them
    int   mSimulateQueueBytes;                              // +0x220  ActualSend adds, GiveTime subtracts
    SimulateQueueEntry* mSimulateQueueStart;                // +0x224  GiveTime pops it
    SimulateQueueEntry* mSimulateQueueEnd;                  // +0x228  ActualSend appends
                                                            // +0x22C  alignment gap before the __int64
    __int64 mSimulateNextIncomingTime;                      // +0x230  ActualReceive
    __int64 mSimulateNextOutgoingTime;                      // +0x238  GiveTime
    int   mPoolCreated;                                     // +0x240  the ctor and CreatePacket add 1
    int   mPoolAvailable;                                   // +0x244  CreatePacket subtracts 1
    PooledLogicalPacket* mPoolAvailableRoot;                // +0x248  PoolReturn pushes; CreatePacket pops
    PooledLogicalPacket* mPoolCreatedRoot;                  // +0x24C  the ctor and CreatePacket push
    int   mRefCount;                                        // +0x250  ctor 1; GiveTime holds a count while it runs
};                                                                                  // 0x258 bytes

}   // namespace UdpLibrary

#endif // UDPMANAGER_H
