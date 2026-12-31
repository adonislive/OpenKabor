// UdpConnection.h -- shared class header. UdpLibrary::UdpConnection.
// UDP: in namespace UdpLibrary; every member named by body correspondence with the 2003
// UdpLibrary source. Parameters that carry one of the UDP classes have the 2003 types;
// the data buffers, the channel (UdpChannel) and the disconnect reason have them too,
// except Init's address, which stays int (with UdpIpAddress the build measured 0 of 4).
// no vtable. Like the 2003 class (PriorityQueueMember, AddressHashTableMember, ConnectCodeHashTableMember)
// it derives from PriorityQueueMember, whose ctor stores -1 at +0 -- the first store of both constructors; the 2002
// build has no hash-table member bases (its HashTable<T> is non-intrusive). mIp at +0x10 is default-constructed
// (UdpIpAddress(0)) by both constructors. `new 0x300`.
#ifndef UDPCONNECTION_H
#define UDPCONNECTION_H

#include "PriorityQueue.h"
#include "UdpIpAddress.h"
#include "UdpManager.h"   // UdpManager::PacketHistoryEntry

namespace UdpLibrary {

class UdpManager;
class UdpReliableChannel;
class UdpConnectionHandler;

// The channel a send goes on (2003 UdpLibrary.hpp:22): InternalSend switches on it.
enum UdpChannel { cUdpChannelUnreliable, cUdpChannelUnreliableUnbuffered, cUdpChannelOrdered, cUdpChannelOrderedUnbuffered,
                  cUdpChannelReliable1, cUdpChannelReliable2, cUdpChannelReliable3, cUdpChannelReliable4, cUdpChannelCount };

class UdpConnection : public PriorityQueueMember {
public:
    class ChannelStatus;   // defined below
    // Why a connection ended (2003 UdpLibrary.hpp, nested in the class as Mac's InternalDisconnect symbol has it;'s
    // reason table): InternalDisconnect stores it in mDisconnectReason.
    enum DisconnectReason { cDisconnectReasonNone, cDisconnectReasonIcmpError, cDisconnectReasonTimeout,
                            cDisconnectReasonOtherSideTerminated, cDisconnectReasonManagerDeleted,
                            cDisconnectReasonConnectFail, cDisconnectReasonApplication,
                            cDisconnectReasonUnreachableConnection, cDisconnectReasonUnacknowledgedTimeout,
                            cDisconnectReasonNewConnectionAttempt, cDisconnectReasonConnectionRefused,
                            cDisconnectReasonMutualConnectError, cDisconnectReasonConnectingToSelf,
                            cDisconnectReasonReliableOverflow, cDisconnectReasonDosAttack, cDisconnectReasonCount };
    UdpConnection(UdpManager* udpManager, UdpIpAddress destIp, int destPort, int timeout);   // 0x00552212
    UdpConnection(UdpManager* udpManager, const UdpManager::PacketHistoryEntry* e);   // 0x00552266
    ~UdpConnection();                                                               // 0x0055246d
    void Release();                                                                 // 0x0049cc96 (2003 inline; out of line in the game's network code)
    void Init(UdpManager* udpManager, int destIp, int destPort);                    // 0x00552309
    void PortUnreachable();                                                         // 0x005524c7
    void InternalDisconnect(int flushTimeout, char p2, DisconnectReason reason);                 // 0x005524e1 (2003: (flushTimeout, reason); p2 nonzero = call the handler's OnTerminated, slot 2 -- 2003 tests the status instead; reason = the 2003 DisconnectReason, stored at +0xe8)
    void ScheduleTimeNow();                                                         // 0x005525e4
    bool Send(UdpChannel channel, const void* data, int dataLen);                   // 0x0055260a
    bool InternalSend(UdpChannel channel, const unsigned char* data, int dataLen, const unsigned char* data2, int dataLen2);   // 0x0055265a
    void PingStatReset();                                                           // 0x0055286d
    void ProcessRawPacket(const UdpManager::PacketHistoryEntry* e);                 // 0x005528ca
    void CallbackRoutePacket(const unsigned char* data, int dataLen);               // 0x00552ae9
    void ProcessCookedPacket(const unsigned char* data, int dataLen);               // 0x00552b2b
    void GiveTime();                                                                // 0x005534a1
    void InternalGiveTime();                                                        // 0x005534cb
    int LastReceive() const;                                                        // 0x005539da
    int ConnectionAge() const;                                                      // 0x00553a0b
    int TotalPendingBytes() const;                                                  // 0x00553a3c
    void RawSend(const unsigned char* data, int dataLen);                           // 0x00553a60
    int ExpireSendBin();                                                            // 0x00553ae1
    int ExpireReceiveBin();                                                         // 0x00553b62
    void PhysicalSend(const unsigned char* data, int dataLen);                      // 0x00553be3
    void BufferedSend(const unsigned char* data, int dataLen, const unsigned char* data2, int dataLen2);   // 0x00553d39
    void FlushMultiBuffer();                                                        // 0x00553e89
    int EncryptNone(unsigned char* destData, const unsigned char* sourceData, int sourceLen);            // 0x00553eca
    int DecryptNone(unsigned char* destData, const unsigned char* sourceData, int sourceLen);            // 0x00553eca (the same code as EncryptNone; eqgame keeps one copy)
    int EncryptUserSupplied(unsigned char* destData, const unsigned char* sourceData, int sourceLen);    // 0x00553ee5
    int DecryptUserSupplied(unsigned char* destData, const unsigned char* sourceData, int sourceLen);    // 0x00553f0a
    int EncryptUserSupplied2(unsigned char* destData, const unsigned char* sourceData, int sourceLen);   // 0x00553f2f
    int DecryptUserSupplied2(unsigned char* destData, const unsigned char* sourceData, int sourceLen);   // 0x00553f54
    int EncryptXorBuffer(unsigned char* destData, const unsigned char* sourceData, int sourceLen);       // 0x00553f79
    int DecryptXorBuffer(unsigned char* destData, const unsigned char* sourceData, int sourceLen);       // 0x00553fcf
    int EncryptXor(unsigned char* destData, const unsigned char* sourceData, int sourceLen);             // 0x0055402d
    int DecryptXor(unsigned char* destData, const unsigned char* sourceData, int sourceLen);             // 0x0055406f
    void SetupEncryptModel();                                                       // 0x005540b7
    void GetChannelStatus(UdpChannel channel, ChannelStatus* channelStatus) const;  // 0x005541bc

    // One encrypt / decrypt pass (2003 UdpLibrary.hpp): SetupEncryptModel picks one per pass by mEncryptMethod.
    typedef int (UdpConnection::*IEncryptFunction)(unsigned char* destData, const unsigned char* sourceData, int sourceLen);
    typedef int (UdpConnection::*IDecryptFunction)(unsigned char* destData, const unsigned char* sourceData, int sourceLen);

    // What GetChannelStatus fills (Mac's GetChannelStatus symbol nests it here; 2003 has the same 12 ints in the same
    // order, names from 2003). GetChannelStatus clears it; for a reliable channel UdpReliableChannel::GetChannelStatus
    // fills it from the channel; ChannelServerApi::GiveTime holds one as a local.
    class ChannelStatus {
    public:
        int totalPendingBytes;              // +0x00  mReliableOutgoingBytes + mLogicalBytesQueued
        int queuedPackets;                  // +0x04  mLogicalPacketsQueued
        int queuedBytes;                    // +0x08  mLogicalBytesQueued
        int incomingLargeTotal;             // +0x0C  mBigDataTargetLen
        int incomingLargeSoFar;             // +0x10  mBigDataLen
        int oldestUnacknowledgedAge;        // +0x14  the time since the first unacked packet's first send; ChannelServerApi::GiveTime disconnects above 30000
        int duplicatePacketsReceived;       // +0x18  mStatDuplicatePacketsReceived
        int resentPacketsAccelerated;       // +0x1C  mStatResentPacketsAccelerated
        int resentPacketsTimedOut;          // +0x20  mStatResentPacketsTimedOut
        int congestionSlowStartThreshhold;  // +0x24  mCongestionSlowStartThreshhold (2003's spelling)
        int congestionWindowSize;           // +0x28  mCongestionWindowSize
        int ackAveragePing;                 // +0x2C  mAveragePingTime
    };                                      // 0x30 bytes

    // Fields (UDP cosmetic pass): our code gives each one's job; the names are the 2003 library's
    // where our code does the same thing with the field.
    UdpConnection* mNextConnection;                         // +0x04  UdpManager::AddConnection / RemoveConnection; GiveTime walks it
    UdpConnection* mPrevConnection;                         // +0x08  AddConnection / RemoveConnection
    UdpConnection* mDisconnectPendingNextConnection;        // +0x0C  KeepUntilDisconnected; ProcessDisconnectPending
    UdpIpAddress mIp;                                       // +0x10  AddressGetConnection compares it
    int   mPort;                                            // +0x14  AddressGetConnection compares it; RawSend
    int   mSimulateQueueBytes;                              // +0x18  UdpManager::ActualSend adds, GiveTime subtracts
    int   mRefCount;                                        // +0x1C  Init 1; the manager holds a count around GiveTime, then Release
    int   mStatus;                                          // +0x20  0 negotiating, 1 connected, 2 disconnected, 3 disconnect pending
    int   mPassThroughData;                                 // +0x24  Init 0; no other access (2003 has it in this slot and reads it only through accessors ours lacks)
    UdpManager* mUdpManager;                                // +0x28  Init; every send goes through it
    int   mConnectCode;                                     // +0x2C  the first ctor's rand(), or read from the request; packet types 1, 2 and 5 carry it
    __int64 mTotalBytesSent;                                // +0x30  RawSend adds the size (Init clears 0xA8 bytes from here)
    __int64 mTotalBytesReceived;                            // +0x38  ProcessRawPacket adds the size
    __int64 mTotalPacketsSent;                              // +0x40  RawSend adds 1
    __int64 mTotalPacketsReceived;                          // +0x48  ProcessRawPacket adds 1
    __int64 mCrcRejectedPackets;                            // +0x50  ProcessRawPacket adds 1 on a CRC mismatch
    __int64 mOrderRejectedPackets;                          // +0x58  ProcessCookedPacket adds 1
    __int64 mDuplicatePacketsReceived;                      // +0x60  ReliablePacket adds 1
    __int64 mResentPacketsAccelerated;                      // +0x68  UdpReliableChannel::GiveTime adds 1
    __int64 mResentPacketsTimedOut;                         // +0x70  UdpReliableChannel::GiveTime adds 1
    __int64 mApplicationPacketsSent;                        // +0x78  Send adds 1
    __int64 mApplicationPacketsReceived;                    // +0x80  CallbackRoutePacket adds 1
    __int64 mIterations;                                    // +0x88  InternalGiveTime adds 1
    int   mMasterPingAge;                                   // +0x90  Init's clear only (2003 has it in this slot and fills it only in GetStats, which ours lacks)
    int   mMasterPingTime;                                  // +0x94  type 8 copies mSyncStatMasterRoundTime; type 7 stores the peer's
    int   mAveragePingTime;                                 // +0x98  type 8: total / count; type 7: the peer's
    int   mLowPingTime;                                     // +0x9C  type 8 copies mSyncStatLow; type 7: the peer's
    int   mHighPingTime;                                    // +0xA0  type 8 copies mSyncStatHigh; type 7: the peer's
    int   mLastPingTime;                                    // +0xA4  type 8: the latest ping; type 7: the peer's
    int   mReliableAveragePing;                             // +0xA8  Init's clear only (2003 has it in this slot and fills it only in GetStats)
    int   Unknown0AC;                                       // +0xAC  unknown: no access found; the gap before the __int64 at +0xB0 (2003 has no field here)
    __int64 mSyncOurSent;                                   // +0xB0  type 7: our sent count - 1; type 8: the count the peer echoes back
    __int64 mSyncOurReceived;                               // +0xB8  type 7: our received count; type 8: the echo
    __int64 mSyncTheirSent;                                 // +0xC0  the peer's count, from types 7 and 8
    __int64 mSyncTheirReceived;                             // +0xC8  the peer's count, from types 7 and 8
    float mPercentSentSuccess;                              // +0xD0  Init's clear only (2003 fills it only in GetStats)
    float mPercentReceivedSuccess;                          // +0xD4  Init's clear only (2003 fills it only in GetStats)
    __int64 mConnectionCreateTime;                          // +0xD8  ConnectionAge subtracts it from Clock()
    int   mConnectAttemptTimeout;                           // +0xE0  the ctor's timeout; InternalGiveTime disconnects (reason 5) past it
    int   mNoDataTimeout;                                   // +0xE4  Init copies it from the manager
    DisconnectReason mDisconnectReason;                     // +0xE8  InternalDisconnect stores its reason
    char  mFlaggedPortUnreachable;                          // +0xEC  Init 0; InternalGiveTime clears it and calls PortUnreachable (no store of 1 found)
    UdpReliableChannel* mChannel[4];                        // +0xF0  InternalSend creates them; InternalGiveTime walks them
    int   mEncryptCode;                                     // +0x100  the second ctor's rand(), or read from type 2; the seed for Crc32 and the xor buffer
    int   mCrcBytes;                                        // +0x104  the second ctor copies it; PhysicalSend and ProcessRawPacket
    int   mEncryptMethod[2];                                // +0x108  the second ctor copies both; SetupEncryptModel
    int   mMaxRawPacketSize;                                // +0x110  InternalSend's limit
    int   Unknown114;                                       // +0x114  unknown: no access found; the gap before the __int64 at +0x118
    __int64 mLastClockSyncTime;                             // +0x118  InternalGiveTime stores Clock() when it sends type 7
    __int64 mDataHoldTime;                                  // +0x120  BufferedSend stores Clock() when the buffer starts
    __int64 mLastSendTime;                                  // +0x128  RawSend stores it; the keep-alive measures from it
    __int64 mLastReceiveTime;                               // +0x130  ProcessRawPacket stores it; LastReceive
    __int64 mLastPortAliveTime;                             // +0x138  InternalGiveTime with SendPortAlive, and RawSend on every send
    char* mMultiBufferData;                                 // +0x140  Init's new; BufferedSend
    char* mMultiBufferPtr;                                  // +0x144  BufferedSend moves it on
    int   mOrderedCountOutgoing;                            // +0x148  Init 0; nothing else (type 0x1A is never sent)
    int   mOrderedCountOutgoing2;                           // +0x14C  InternalSend adds 1 and sends it in type 0x1B, for channels 2 and 3
    unsigned short mOrderedStampLast;                       // +0x150  ProcessCookedPacket rejects a type 0x1A stamp behind it (compared unsigned)
    unsigned short mOrderedStampLast2;                      // +0x152  the same for type 0x1B
    IEncryptFunction mEncryptFunction[2];                   // +0x154  SetupEncryptModel stores the Encrypt functions; PhysicalSend calls them
    IDecryptFunction mDecryptFunction[2];                   // +0x15C  SetupEncryptModel stores the Decrypt functions; ProcessRawPacket calls them
    char* mEncryptXorBuffer;                                // +0x164  SetupEncryptModel allocates it; the dtor deletes it
    int   mEncryptExpansionBytes;                           // +0x168  SetupEncryptModel sums it
    int   mSyncTimeDelta;                                   // +0x16C  type 8: the sender's clock - Clock() + half the ping
    int   mSyncStatTotal;                                   // +0x170  ProcessCookedPacket adds each ping
    int   mSyncStatCount;                                   // +0x174  ProcessCookedPacket adds 1
    int   mSyncStatLow;                                     // +0x178  the lowest ping
    int   mSyncStatHigh;                                    // +0x17C  the highest ping
    int   mSyncStatLast;                                    // +0x180  the latest ping
    int   mSyncStatMasterRoundTime;                         // +0x184  kept unless a ping is much worse or stale; InternalGiveTime tests it
    __int64 mSyncStatMasterFixupTime;                       // +0x188  stored with mSyncStatMasterRoundTime
    char  mGettingTime;                                     // +0x190  GiveTime sets it around InternalGiveTime; ScheduleTimeNow does nothing while it is set
    UdpConnectionHandler* mHandler;                         // +0x194  ChannelServerApi's ctor stores itself; the callbacks
    int   mKeepAliveDelay;                                  // +0x198  Init copies it from the manager
    __int64 mDisconnectFlushStamp;                          // +0x1A0  InternalDisconnect stores Clock()
    int   mDisconnectFlushTimeout;                          // +0x1A8  InternalDisconnect's first argument
    int   mLastSendBin;                                     // +0x1AC  ExpireSendBin: the slot, Clock() / 25
    int   mLastReceiveBin;                                  // +0x1B0  ExpireReceiveBin
    int   mOutgoingBytesLastSecond;                         // +0x1B4  the sum of mSendBin (40 bins of 25 ms)
    int   mIncomingBytesLastSecond;                         // +0x1B8  the sum of mReceiveBin
    int   mSendBin[40];                                     // +0x1BC  Init clears 0xA0 bytes; RawSend
    int   mReceiveBin[40];                                  // +0x25C  Init clears 0xA0 bytes; ProcessRawPacket
};                                                                                  // 0x300 bytes

}   // namespace UdpLibrary

#endif // UDPCONNECTION_H