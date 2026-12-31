#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"
#include "UdpReliableChannel.h"   // the channel objects are UdpReliableChannel
#include "UdpConnectionHandler.h"
#include "UdpConnection.h"
// 0x00552b2b UdpConnection::ProcessCookedPacket
// __EH_prolog SEH frame driven by `new UdpReliableChannel(...)` in the reliable-packet case.
#pragma optimize("s", on)

#define B(x) ((unsigned int)(unsigned char)(x))
// UdpLibrary.hpp:1729 -- UdpMisc::GetValue32 is a FLAT 4-term OR, not a nested chain.
static __inline unsigned int GetValue32(const void* buffer)
{
    const unsigned char* bufptr = (const unsigned char*)buffer;
    return ((*bufptr << 24) | (*(bufptr + 1) << 16) | (*(bufptr + 2) << 8) | *(bufptr + 3));
}
#define BE32(p) GetValue32(p)
#define BE16(p) ((unsigned short)((B((p)[0])<<8) | B((p)[1])))
static __inline unsigned short GetValue16(const void* buffer)
{
    const unsigned char* bufptr = (const unsigned char*)buffer;
    return((unsigned short)((*bufptr << 8) | *(bufptr + 1)));
}
static __inline unsigned int GetValue32w(const void* buffer)
{
    const unsigned char* bufptr = (const unsigned char*)buffer;
    const unsigned char* bufptr2 = bufptr + 2;
    return ((*bufptr << 24) | (*(bufptr + 1) << 16) | (*bufptr2 << 8) | *(bufptr2 + 1));
}
static __inline unsigned int GetValue32b(const void* buffer)
{
    const unsigned char* bufptr = (const unsigned char*)buffer;
    const unsigned char* bufptr1 = bufptr + 1;
    return ((*bufptr << 24) | (*bufptr1 << 16) | (*(bufptr1 + 1) << 8) | *(bufptr1 + 2));
}
static __inline unsigned short GetValue16r(const void* buffer)
{
    const unsigned char* bufptr = (const unsigned char*)buffer;
    const unsigned char* bufptr1 = bufptr + 1;
    return((unsigned short)((*bufptr << 8) | *bufptr1));
}
static __inline unsigned char RdByte(const void* buffer)
{
    const unsigned char* bufptr = (const unsigned char*)buffer;
    return *bufptr;
}
static __inline int RdInt(const int* p)
{
    return *p;
}
static __inline __int64 RdI64(const __int64* p)
{
    return *p;
}

// UdpLibrary::UdpMisc::GetValue64 0x005533b6 (UdpMisc.h)
// UdpLibrary::UdpMisc::SyncStampShortDeltaTime 0x005551e7 (UdpMisc.h)
// UdpLibrary::UdpMisc::PutValue64 0x00553339 (UdpMisc.h)
// UdpLibrary::UdpMisc::GetVariableValue 0x005552e4 (UdpMisc.h)

// UdpConnection::Configuration (2003 name) -- the 20 bytes a type 2 packet carries; they are stored over
// mEncryptCode .. mMaxRawPacketSize (+0x100 .. +0x113), 2003's `Configuration mConnectionConfig`.
struct Configuration {
    int encryptCode;            // +0
    int crcBytes;               // +4
    int encryptMethod[2];       // +8, +12
    int maxRawPacketSize;       // +16
};

// label: wire-packet layouts, local types as in 2003's UdpLibrary.cpp; they describe packet bytes, not a class of ours.
// UdpPacketClockSync (2003 name) -- case 7.  zeroByte/packetType are dead stores, DSE removes them.
struct UdpPacketClockSync {
    unsigned char zeroByte, packetType;   // +0, +1
    unsigned short timeStamp;             // +2
    int          masterPingTime;          // +4
    int          averagePingTime;         // +8
    int          lowPingTime;             // +12
    int          highPingTime;            // +16
    int          lastPingTime;            // +20
    __int64 ourSent;                      // +24
    __int64 ourReceived;                  // +32
};

// UdpPacketClockReflect (2003 name) -- case 8.
struct UdpPacketClockReflect {
    unsigned char zeroByte, packetType;   // +0, +1
    unsigned short timeStamp;             // +2
    unsigned int serverSyncStampLong;     // +4
    __int64 yourSent;                     // +8
    __int64 yourReceived;                 // +16
    __int64 ourSent;                      // +24
    __int64 ourReceived;                  // +32
};

static __inline int GetInducedLag(const UdpLibrary::UdpManager* m)
{
    return m->mProcessingInducedLag;
}

// 0x00552b2b
void UdpLibrary::UdpConnection::ProcessCookedPacket(const unsigned char* packetData, int remainingSize)
{
    unsigned char sendBuf[0x100];
    unsigned char* bufPtr;
    if (mUdpManager == 0) return;
    const unsigned char* pd = packetData;
    int rs = remainingSize;
    if (pd[0] == 0 && rs > 1) {
        const unsigned char* pd1 = pd + 1;
        int packetType = pd[1];
        switch (packetType) {
        case 0x19: {   // multi-packet, variable-length sizes
            const unsigned char* cur = pd + 2;
            const unsigned char* endp = pd + rs;
            while (cur < endp) {
                unsigned int len;
                int hl = UdpLibrary::UdpMisc::GetVariableValue(cur, &len);   // 0x005552e4
                cur += hl;
                this->ProcessCookedPacket(cur, (int)len);
                cur += len;
            }
            return;
        }

        case 3: {   // multi-packet, one-byte sizes
            const unsigned char* cur = pd + 2;
            const unsigned char* endp = pd + rs;
            if (cur < endp) {
                do {
                    int len = *cur;
                    cur++;
                    this->ProcessCookedPacket(cur, len);
                    cur += len;
                } while (cur < endp);
            }
            return;
        }

        case 2: {   // connect confirm: take the server's configuration
            Configuration cb;
            unsigned int session2 = BE32(pd + 2);
            cb.encryptCode = GetValue32w(pd + 6);
            cb.crcBytes = pd[0xa];
            {
                int* q = &cb.encryptMethod[0];
                int i = 0;
                do {
                    *q = pd[0xb + i];
                    i++;
                    q++;
                } while (i < 2);
            }
            cb.maxRawPacketSize = GetValue32w(pd + 0xd);
            if (mStatus == 0 && (unsigned int)mConnectCode == session2) {
                *(Configuration*)&mEncryptCode = cb;   // label: the five fields +0x100..+0x113 as one copy (2003: mConnectionConfig = config);
                                                       // five separate stores measured 2082 B, not 2062 B (registers move)
                SetupEncryptModel(); // 0x005540b7
                UdpConnectionHandler* h = mHandler;
                mStatus = 1;
                if (h) h->OnConnectComplete(this);
            }
            return;
        }

        case 1: {   // connect request: answer with type 2
            int session = mConnectCode;
            if (GetValue32b(pd + 6) == (unsigned int)session) {
            int cap = (int)BE32(pd + 0xa);
            int* pmax = &mMaxRawPacketSize;
            int* sel = (*pmax < cap) ? pmax : &cap;
            int clamped = *sel;
            *pmax = clamped;
            sendBuf[0] = 0;
            sendBuf[1] = 2;
            sendBuf[2] = (unsigned char)((unsigned int)session >> 24);
            sendBuf[3] = (unsigned char)((unsigned int)session >> 16);
            sendBuf[4] = (unsigned char)((unsigned int)session >> 8);
            sendBuf[5] = (unsigned char)session;
            unsigned int code = (unsigned int)RdInt(&mEncryptCode);
            sendBuf[6] = (unsigned char)(code >> 24);
            sendBuf[7] = (unsigned char)(code >> 16);
            sendBuf[8] = (unsigned char)(code >> 8);
            sendBuf[9] = (unsigned char)code;
            sendBuf[10] = (unsigned char)RdInt(&mCrcBytes);
            bufPtr = &sendBuf[11];
            int* src = &mEncryptMethod[0];
            int n = 2;
            do {
                *bufPtr = (unsigned char)*src;
                src++;
                bufPtr++;
                n--;
            } while (n);
            unsigned char* q = bufPtr;
            *q++ = (unsigned char)((unsigned int)clamped >> 24);
            *q++ = (unsigned char)((unsigned int)clamped >> 16);
            *q++ = (unsigned char)((unsigned int)clamped >> 8);
            *q = (unsigned char)clamped;

            RawSend(sendBuf, (int)(bufPtr - sendBuf) + 4); // 0x00553a60
            return;
            }
            InternalDisconnect(0, 0, cDisconnectReasonNewConnectionAttempt);   // 0x005524e1
            return;
        }

        case 0:   // an application packet
            CallbackRoutePacket(pd1, rs - 1); // 0x00552ae9
            return;

        case 5: {   // terminate
            if (RdInt(&mConnectCode) != (int)GetValue32w(pd + 2)) return;
            InternalDisconnect(0, 1, cDisconnectReasonOtherSideTerminated);   // 0x005524e1
            return;
        }

        case 8: {   // clock reflect: the ping statistics
            if (GetInducedLag(mUdpManager) > 1000) return;
            UdpPacketClockReflect pp;
            pp.timeStamp = GetValue16r(pd + 2);
            pp.serverSyncStampLong = BE32(pd + 4);
            pp.yourSent = UdpLibrary::UdpMisc::GetValue64(pd + 8); // 0x005533b6
            pp.yourReceived = UdpLibrary::UdpMisc::GetValue64(pd + 0x10); // 0x005533b6
            pp.ourSent = UdpLibrary::UdpMisc::GetValue64(pd + 0x18); // 0x005533b6
            pp.ourReceived = UdpLibrary::UdpMisc::GetValue64(pd + 0x20); // 0x005533b6
            int diff = UdpLibrary::UdpMisc::SyncStampShortDeltaTime(pp.timeStamp, (int)UdpLibrary::UdpMisc::Clock());
            mSyncStatCount += 1;
            mSyncStatTotal += diff;
            if (mSyncStatLow == 0 || diff < mSyncStatLow) mSyncStatLow = diff;
            if (diff > mSyncStatHigh) mSyncStatHigh = diff;
            mSyncStatLast = diff;
            __int64 last = mSyncStatMasterFixupTime;
            __int64 elapsed = UdpLibrary::UdpMisc::Clock() - last;
            int timeDelta;
            if (elapsed > 2000000000i64) timeDelta = 2000000000; else timeDelta = (int)elapsed;
            if (diff <= mSyncStatMasterRoundTime + 0x14 || timeDelta > 120000) {
                if (diff < mSyncStatMasterRoundTime * 2 || timeDelta > 240000) {
                    mSyncTimeDelta = (int)((pp.serverSyncStampLong - (unsigned int)UdpLibrary::UdpMisc::Clock()) + (unsigned int)(diff / 2));
                    mSyncStatMasterFixupTime = UdpLibrary::UdpMisc::Clock();
                    mSyncStatMasterRoundTime = diff;
                }
            }
            int avg = (mSyncStatCount > 0) ? (mSyncStatTotal / mSyncStatCount) : 0;
            mAveragePingTime = avg;
            mHighPingTime = RdInt(&mSyncStatHigh);
            mLowPingTime = RdInt(&mSyncStatLow);
            mLastPingTime = diff;
            mMasterPingTime = RdInt(&mSyncStatMasterRoundTime);
            mSyncOurReceived = RdI64(&pp.yourReceived);
            mSyncOurSent = pp.yourSent;
            mSyncTheirReceived = pp.ourReceived;
            mSyncTheirSent = pp.ourSent;
            return;
        }

        case 7: {   // clock sync: answer with type 8, keep the peer's statistics
            if (GetInducedLag(mUdpManager) > 1000) return;
            UdpPacketClockSync pp;
            pp.timeStamp = GetValue16(pd + 2);
            pp.masterPingTime = BE32(pd + 4);
            pp.averagePingTime = BE32(pd + 8);
            pp.lowPingTime = BE32(pd + 0xc);
            pp.highPingTime = BE32(pd + 0x10);
            pp.lastPingTime = BE32(pd + 0x14);
            pp.ourSent = UdpLibrary::UdpMisc::GetValue64(pd + 0x18); // 0x005533b6
            pp.ourReceived = UdpLibrary::UdpMisc::GetValue64(pd + 0x20); // 0x005533b6
            sendBuf[0] = 0;
            sendBuf[1] = 8;
            sendBuf[2] = (unsigned char)(pp.timeStamp >> 8);
            sendBuf[3] = (unsigned char)pp.timeStamp;
            int t = (int)UdpLibrary::UdpMisc::Clock();
            sendBuf[4] = (unsigned char)((unsigned int)t >> 24);
            sendBuf[5] = (unsigned char)((unsigned int)t >> 16);
            sendBuf[6] = (unsigned char)((unsigned int)t >> 8);
            sendBuf[7] = (unsigned char)t;
            bufPtr = &sendBuf[8];
            bufPtr += UdpLibrary::UdpMisc::PutValue64(bufPtr, pp.ourSent); // 0x00553339
            bufPtr += UdpLibrary::UdpMisc::PutValue64(bufPtr, pp.ourReceived); // 0x00553339
            bufPtr += UdpLibrary::UdpMisc::PutValue64(bufPtr, mTotalPacketsSent); // 0x00553339
            bufPtr += UdpLibrary::UdpMisc::PutValue64(bufPtr, mTotalPacketsReceived); // 0x00553339
            PhysicalSend(sendBuf, (int)(bufPtr - sendBuf)); // 0x00553be3
            mAveragePingTime = pp.averagePingTime;
            mHighPingTime = pp.highPingTime;
            mLowPingTime = pp.lowPingTime;
            mLastPingTime = pp.lastPingTime;
            mMasterPingTime = pp.masterPingTime;
            mSyncOurReceived = mTotalPacketsReceived;
            mSyncOurSent = mTotalPacketsSent - 1;
            mSyncTheirReceived = pp.ourReceived;
            mSyncTheirSent = pp.ourSent;
            return;
        }

        case 9: case 0xa: case 0xb: case 0xc:
        case 0xd: case 0xe: case 0xf: case 0x10: {   // reliable data / fragment on channel (type - 9) % 4
            int idx = (packetType - 9) % 4;
            UdpReliableChannel** slot = &mChannel[idx];
            if (*slot == 0) {
                *slot = new UdpLibrary::UdpReliableChannel(idx, this, &mUdpManager->mParams.reliable[idx]);
            }
            (*slot)->ReliablePacket(pd, rs); // 0x00554a8a
            return;
        }

        case 0x11: case 0x12: case 0x13: case 0x14: {   // ack
            UdpReliableChannel* h = mChannel[packetType - 0x11];
            if (h) h->AckPacket(pd, rs); // 0x00553472
            return;
        }

        case 0x15: case 0x16: case 0x17: case 0x18: {   // ack all
            UdpReliableChannel* h = mChannel[packetType - 0x15];
            if (h) h->AckAllPacket(pd, rs); // 0x00554d91
            return;
        }

        case 0x1a: {   // ordered
            unsigned short orderedStamp = BE16(pd + 2);
            int diff = (int)(unsigned int)orderedStamp - (int)mOrderedStampLast;
            if (diff <= 0) diff += 0x10000;
            if (diff < 0x7530) {
                mOrderedStampLast = orderedStamp;
                CallbackRoutePacket(pd + 4, rs - 4); // 0x00552ae9
            } else {
                mOrderRejectedPackets += 1;
                mUdpManager->mOrderRejectedPackets += 1;
            }
            return;
        }

        case 0x1b: {   // ordered, second stamp
            unsigned short orderedStamp = BE16(pd + 2);
            int diff = (int)(unsigned int)orderedStamp - (int)mOrderedStampLast2;
            if (diff <= 0) diff += 0x10000;
            if (diff < 0x7530) {
                mOrderedStampLast2 = orderedStamp;
                CallbackRoutePacket(pd + 4, rs - 4); // 0x00552ae9
            } else {
                mOrderRejectedPackets += 1;
                mUdpManager->mOrderRejectedPackets += 1;
            }
            goto done;
        }

        case 0x1d: {   // unreachable connection
            InternalDisconnect(0, 1, cDisconnectReasonUnreachableConnection);   // 0x005524e1
            return;
        }

        default:
            break;
        }
    }
    else {
        CallbackRoutePacket(pd, rs); // 0x00552ae9
    }
done: ;
}
