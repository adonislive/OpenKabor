// UdpReliableChannel.h -- shared class header. UdpLibrary::UdpReliableChannel.
// UDP: in namespace UdpLibrary; every member named by body correspondence with the 2003
// UdpLibrary source. Parameters that carry one of the UDP classes have the 2003 types,
// and so do the data buffers and the packet mode; the reliable ids stay 32-bit, as eqgame's are. `new 0x98`.
#ifndef UDPRELIABLECHANNEL_H
#define UDPRELIABLECHANNEL_H

#include "UdpManager.h"   // UdpManager::ReliableConfig (mConfig)
#include "UdpConnection.h"   // UdpConnection::ChannelStatus

namespace UdpLibrary {

class UdpConnection;
class LogicalPacket;
template<class T> class PointerDeque;

class UdpReliableChannel {
public:
    enum ReliablePacketMode { cReliablePacketModeReliable, cReliablePacketModeFragment, cReliablePacketModeDelivered };   // 2003 UdpLibrary.hpp:1525: ProcessPacket 0x00554cea's mode, IncomingQueueEntry::mMode
    // Nested classes (2003 header: UdpReliableChannel::PhysicalPacket / IncomingQueueEntry).
    class PhysicalPacket {                  // 0x30 B: the array at this+0x68 that Ack indexes; TAKP layout: mParent at +0
    public:
        PhysicalPacket();                   // 0x00554f1e
        ~PhysicalPacket();                  // 0x00554f24 -- the same code as ~IncomingQueueEntry; eqgame keeps one copy (identical-code folding)
        const LogicalPacket* mParent;       // +0x00 GiveTime stores the queue's next packet (AddRef); Ack and the dtor Release it (as 2003)
        char* mDataPtr;                     // +0x04 GiveTime: the logical packet's data + the offset; BufferedSend is handed it; Ack clears it
        int   mDataLen;                     // +0x08 GiveTime stores the bytes; Ack subtracts it from mReliableOutgoingBytes
        int   Unknown0C;                    // +0x0C unknown: no access found; the gap before the __int64 at +0x10
        __int64 mFirstTimeStamp;            // +0x10 GiveTime clears it and sets it once; the unacked timeout measures from it
        __int64 mLastTimeStamp;             // +0x18 GiveTime's resend check
        int   mResendDelay;                 // +0x20 GiveTime: the channel's mAveragePingTime with the config's percent and adjust
        int   mReliableId;                  // +0x24 GiveTime stores mReliableOutgoingId and sends its low 16 bits
        char  mIsFragment;                  // +0x28 GiveTime stores 1 or 0; 1 sends packet type 0xD instead of 9
    };
    class IncomingQueueEntry {              // 0x08 B: the array at this+0x88
    public:
        IncomingQueueEntry();               // 0x00554f14 -- the same code as StringItem::StringItem; eqgame keeps one copy
        ~IncomingQueueEntry();              // 0x00554f24
        LogicalPacket* mPacket;             // +0x00 ReliablePacket stores a packet held for later (CreatePacket); released when processed (as 2003)
        ReliablePacketMode mMode;           // +0x04 ReliablePacket 0x00554a8a stores the packet's mode; Delivered once processed out of order (2003's type)
    };

    UdpReliableChannel(int channelNumber, UdpConnection* con, UdpManager::ReliableConfig* config);   // 0x005541f5
    ~UdpReliableChannel();                                                          // 0x00554455
    void Send(const LogicalPacket* packet);                                         // 0x005544b0
    int GiveTime();                                                                 // 0x005544ee
    void GetChannelStatus(UdpConnection::ChannelStatus* channelStatus) const;       // 0x005549be
    void ReliablePacket(const unsigned char* data, int dataLen);                    // 0x00554a8a
    int GetReliableIncomingId(int reliableStamp) const;                             // 0x00554cb8
    void ProcessPacket(ReliablePacketMode mode, const unsigned char* data, int dataLen);   // 0x00554cea
    void AckPacket(const unsigned char* data, int dataLen);                         // 0x00553472
    void AckAllPacket(const unsigned char* data, int dataLen);                      // 0x00554d91
    void Ack(int reliableId);                                                       // 0x00554df5

    // Fields (UDP cosmetic pass): our code gives each one's job; the names are the 2003 library's.
    UdpManager::ReliableConfig mConfig;                     // +0x00  the ctor copies the manager's config for this channel
    UdpConnection* mUdpConnection;                          // +0x24  the ctor's second argument
    __int64 mLastTimeStampAcknowledged;                     // +0x28  Ack stores the acked packet's send time; GiveTime compares for an accelerated resend
    __int64 mTrickleLastSend;                               // +0x30  GiveTime stores the time; trickleRate measures from it
    int   mChannelNumber;                                   // +0x38  the ctor's first argument; GiveTime adds it to the packet type
    int   mReliableOutgoingId;                              // +0x3C  GiveTime assigns ids from it; AckPacket
    int   mReliableOutgoingPendingId;                       // +0x40  Ack's lower bound; the loop moves it past acked packets
    int   mReliableOutgoingBytes;                           // +0x44  Ack subtracts the packet size; TotalPendingBytes adds it
    int   mLogicalBytesQueued;                              // +0x48  Send adds the size; TotalPendingBytes adds it
    int   mLogicalPacketsQueued;                            // +0x4C  Send adds 1; GiveTime subtracts 1
    char* mBigDataPtr;                                      // +0x50  ProcessPacket reassembles into it
    int   mBigDataLen;                                      // +0x54  ProcessPacket adds each piece
    int   mBigDataTargetLen;                                // +0x58  ProcessPacket reads it from the first piece
    int   mAveragePingTime;                                 // +0x5C  ctor 0x320; Ack averages it; a timeout adds 100 up to 0x1388
    int   mMaxDataBytes;                                    // +0x60  ctor: the packet size less the overheads and 4
    int   mFragmentNextPos;                                 // +0x64  ctor 0; GiveTime's offset into the logical packet
    PhysicalPacket* mPhysicalPackets;                       // +0x68  ctor new[] of maxOutstandingPackets
    PointerDeque<const LogicalPacket>* mLogicalPackets;     // +0x6C  Send pushes; GiveTime pops
    int   mCongestionWindowStart;                           // +0x70  ctor; GiveTime resets the window to it when nothing is left to send
    int   mCongestionWindowSize;                            // +0x74  Ack grows it; an accelerated resend halves it; a timeout resets it
    int   mCongestionWindowLargest;                         // +0x78  Ack keeps the largest window; GiveTime resets the threshold to it
    int   mCongestionSlowStartThreshhold;                   // +0x7C  ctor: the lower of maxOutstandingBytes and count * size (2003's spelling)
    char  mMaxxedOutCurrentWindow;                          // +0x80  GiveTime sets it when it filled the window; Ack grows the window only then
    int   mReliableIncomingId;                              // +0x84  ReliablePacket adds 1; GetReliableIncomingId
    IncomingQueueEntry* mReliableIncoming;                  // +0x88  ctor new[] of maxInstandingPackets
    int   mStatDuplicatePacketsReceived;                    // +0x8C  ReliablePacket adds 1
    int   mStatResentPacketsAccelerated;                    // +0x90  GiveTime adds 1 on a resend where a later packet was already acked
    int   mStatResentPacketsTimedOut;                       // +0x94  GiveTime adds 1 beside the timeout
};                                                                                  // 0x98 bytes

}   // namespace UdpLibrary

#endif // UDPRELIABLECHANNEL_H