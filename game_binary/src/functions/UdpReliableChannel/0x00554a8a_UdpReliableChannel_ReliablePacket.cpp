#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
// 0x00554a8a UdpReliableChannel::ReliablePacket
// member function (ECX=this), this=ESI (/Os), RET 8

#pragma optimize("s", on)
#pragma optimize("y", off)

#include "UdpReliableChannel.h"
#include "LogicalPacket.h"   // UdpLibrary::LogicalPacket (UDP)
// 0x00554a8a
void UdpLibrary::UdpReliableChannel::ReliablePacket(const unsigned char* packetData, int packetSize)
{
    int received;
    unsigned char buf[0x100];
    LogicalPacket* h;

    int b1 = packetData[1];
    unsigned short seq16 = (unsigned short)((packetData[2] << 8) | packetData[3]);
    received = GetReliableIncomingId(seq16);
    ReliablePacketMode handlerType = (ReliablePacketMode)((b1 - 9) / 4);
    int curSeq = mReliableIncomingId;
    int upper = mConfig.maxInstandingPackets + curSeq;

    if (received < upper) {
        if (curSeq <= received) {
            if (curSeq == received) {
                // process now (fallthrough, curSeq == received)
                ProcessPacket(handlerType, packetData + 4, packetSize - 4); // 0x00554cea
                while (1) {
                    mReliableIncomingId++;
                    if (mReliableIncoming[mReliableIncomingId % mConfig.maxInstandingPackets].mPacket == 0) goto ack;
                    int idx = mReliableIncomingId % mConfig.maxInstandingPackets;
                    IncomingQueueEntry* slot = mReliableIncoming + idx;
                    if (slot->mMode != cReliablePacketModeDelivered) {
                        // label: the original keeps the packet pointer in packetSize's stack slot, and taking packetSize's address (the
                        // "+= 0" below) keeps it there; without these two lines measured 552 B (this path) / 538 B (the out-of-order path), not 558 B.
                        packetSize = (int)slot->mPacket;
                        idx += (int)(&packetSize - &packetSize);
                        IncomingQueueEntry** pb = &mReliableIncoming;
                        h = (*pb)[idx].mPacket;
                        ProcessPacket(mReliableIncoming[idx].mMode, (const unsigned char*)h->GetDataPtr(), h->GetDataLen()); // 0x00554cea
                    }
                    mReliableIncoming[idx].mPacket->Release();
                    mReliableIncoming[idx].mPacket = 0;
                }
            } else {
                // queue (curSeq < received)
                int idx = received % mConfig.maxInstandingPackets;
                if (mReliableIncoming[idx].mPacket == 0) {
                    mReliableIncoming[idx].mMode = handlerType;
                    void* newH = mUdpConnection->mUdpManager->CreatePacket(packetData + 4, packetSize - 4, 0, 0); // 0x00552101
                    mReliableIncoming[idx].mPacket = (LogicalPacket*)newH;
                    if (handlerType == cReliablePacketModeReliable && mConfig.outOfOrder != 0) {
                        // label: as above (the packet pointer in packetSize's slot).
                        packetSize = (int)mReliableIncoming[idx].mPacket;
                        idx += (int)(&packetSize - &packetSize);
                        IncomingQueueEntry** pf = &mReliableIncoming;
                        h = (*pf)[idx].mPacket;
                        ProcessPacket(cReliablePacketModeReliable, (const unsigned char*)h->GetDataPtr(), h->GetDataLen()); // 0x00554cea
                        mReliableIncoming[idx].mMode = cReliablePacketModeDelivered;
                    }
                } else {
                    // err 2 (queue slot occupied)
                    UdpConnection* conn = mUdpConnection;
                    mStatDuplicatePacketsReceived++;
                    conn->mDuplicatePacketsReceived++;
                    UdpManager* ext = mUdpConnection->mUdpManager;
                    ext->mDuplicatePacketsReceived++;
                }
            }
        } else {
            // err 1 (curSeq > received)
            UdpConnection* conn = mUdpConnection;
            mStatDuplicatePacketsReceived++;
            conn->mDuplicatePacketsReceived++;
            UdpManager* ext = mUdpConnection->mUdpManager;
            ext->mDuplicatePacketsReceived++;
        }

    ack:
        buf[0] = 0;
        if (mReliableIncomingId > received) {
            short s = (short)mReliableIncomingId - 1;
            buf[1] = (unsigned char)((unsigned char)mChannelNumber + 0x15);
            buf[3] = (unsigned char)s;
            buf[2] = (unsigned char)((unsigned short)s >> 8);
        } else {
            buf[3] = (unsigned char)received;
            buf[1] = (unsigned char)((unsigned char)mChannelNumber + 0x11);
            buf[2] = (unsigned char)((unsigned short)received >> 8);
        }
        mUdpConnection->BufferedSend(buf, 4, 0, 0); // 0x00553d39
    }
}
