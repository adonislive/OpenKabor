#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "PriorityQueue.h"   // UdpLibrary::PriorityQueue (UDP)
namespace UdpLibrary { class UdpConnection; }
#include "UdpMisc.h"
#include "UdpConnectionHandler.h"
// 0x005534cb UdpConnection::InternalGiveTime

// UdpLibrary::UdpMisc::PutValue32 0x005525be (UdpMisc.h)
// UdpLibrary::UdpMisc::PutValue64 0x00553339 (UdpMisc.h)

// 0x005534cb
void UdpLibrary::UdpConnection::InternalGiveTime()
{
    int minTimeValue = 600000;
    unsigned char packetBuffer[256];

    mIterations += 1;

    int state = mStatus;
    switch (state) {
    case 1:
    case 3:
        if (mFlaggedPortUnreachable != 0) {
            mFlaggedPortUnreachable = 0;
            PortUnreachable();
        }
        if (mUdpManager->mParams.clockSyncDelay > 0) {
            __int64 stored = mLastClockSyncTime;
            __int64 d = UdpLibrary::UdpMisc::Clock() - stored;
            int el = (d > 2000000000) ? 2000000000 : (int)d;
            if (el > mUdpManager->mParams.clockSyncDelay ||
                (mSyncStatMasterRoundTime > 3000 && el > 2000) ||
                (mSyncStatMasterRoundTime > 1000 && el > 5000) ||
                (mSyncStatCount < 2 && el > 10000)) {
                int avg;
                if (mSyncStatCount > 0) avg = mSyncStatTotal / mSyncStatCount;
                else avg = 0;
                packetBuffer[0] = 0;
                packetBuffer[1] = 7;
                unsigned short seq = (unsigned short)UdpLibrary::UdpMisc::Clock();
                packetBuffer[2] = (unsigned char)(seq >> 8);
                packetBuffer[3] = (unsigned char)seq;
                int n = UdpLibrary::UdpMisc::PutValue32(packetBuffer + 4, mSyncStatMasterRoundTime); // 0x005525be
                unsigned char* bufPtr = packetBuffer + 4 + n;
                n = UdpLibrary::UdpMisc::PutValue32(bufPtr, avg);                bufPtr += n;
                n = UdpLibrary::UdpMisc::PutValue32(bufPtr, mSyncStatLow);    bufPtr += n;
                n = UdpLibrary::UdpMisc::PutValue32(bufPtr, mSyncStatHigh);    bufPtr += n;
                n = UdpLibrary::UdpMisc::PutValue32(bufPtr, mSyncStatLast);    bufPtr += n;
                n = UdpLibrary::UdpMisc::PutValue64(bufPtr, mTotalPacketsSent + 1);  bufPtr += n;   // 0x00553339
                n = UdpLibrary::UdpMisc::PutValue64(bufPtr, mTotalPacketsReceived);  bufPtr += n;   // 0x00553339
                PhysicalSend(packetBuffer, (int)(bufPtr - packetBuffer));
                mLastClockSyncTime = UdpLibrary::UdpMisc::Clock();
                el = 0;
            }
            int delay = mUdpManager->mParams.clockSyncDelay - el;
            int* sel;
            if (delay < minTimeValue) sel = &delay; else sel = &minTimeValue;
            minTimeValue = *sel;
        }
        {
            int i = 0;
            UdpReliableChannel** q = mChannel;
            do {
                if (*q != 0) {
                    int tr = (*q)->GiveTime();
                    if (mUdpManager == 0) return;
                    int* sel;
                    if (tr < minTimeValue) sel = &tr; else sel = &minTimeValue;
                    minTimeValue = *sel;
                }
                i++;
                q++;
            } while (i < 4);
        }
        if (mMultiBufferPtr - mMultiBufferData > 2) {
            __int64 stored = mDataHoldTime;
            __int64 d = UdpLibrary::UdpMisc::Clock() - stored;
            int e = (d > 2000000000) ? 2000000000 : (int)d;
            if (e >= mUdpManager->mParams.maxDataHoldTime) {
                FlushMultiBuffer();
            }
            else {
                int cand = mUdpManager->mParams.maxDataHoldTime - e;
                int* sel;
                if (cand < minTimeValue) sel = &cand; else sel = &minTimeValue;
                minTimeValue = *sel;
            }
        }
        {
            __int64 stored = mLastSendTime;
            __int64 d = UdpLibrary::UdpMisc::Clock() - stored;
            int e = (d > 2000000000) ? 2000000000 : (int)d;
            if (mKeepAliveDelay > 0) {
                if (e >= mKeepAliveDelay) {
                    packetBuffer[0] = 0;
                    packetBuffer[1] = 6;
                    PhysicalSend(packetBuffer, 2);
                    e = 0;
                }
                int cand = mKeepAliveDelay - e;
                int* sel;
                if (cand < minTimeValue) sel = &cand; else sel = &minTimeValue;
                minTimeValue = *sel;
            }
        }
        if (mUdpManager->mParams.portAliveDelay > 0) {
            __int64 stored = mLastPortAliveTime;
            __int64 d = UdpLibrary::UdpMisc::Clock() - stored;
            int e = (d > 2000000000) ? 2000000000 : (int)d;
            if (e >= mUdpManager->mParams.portAliveDelay) {
                mLastPortAliveTime = UdpLibrary::UdpMisc::Clock();
                mUdpManager->SendPortAlive(mIp, mPort); // 0x00551f37
                e = 0;
            }
            int cand = mUdpManager->mParams.portAliveDelay - e;
            int* sel;
            if (cand < minTimeValue) sel = &cand; else sel = &minTimeValue;
            minTimeValue = *sel;
        }
        if (mStatus == 3) {
            __int64 stored = mDisconnectFlushStamp;
            __int64 d = UdpLibrary::UdpMisc::Clock() - stored;
            int e = (d > 2000000000) ? 2000000000 : (int)d;
            int cand = mDisconnectFlushTimeout - e;
            if (cand < 0 || TotalPendingBytes() == 0) { // 0x00553a3c
                InternalDisconnect(0, 0, mDisconnectReason);
                return;
            }
            int* sel;
            if (cand < minTimeValue) sel = &cand; else sel = &minTimeValue;
            minTimeValue = *sel;
        }
        if (mNoDataTimeout <= 0) goto LAB_5539a1;
        {
            int lt = LastReceive(); // 0x005539da
            if (lt >= mNoDataTimeout) {
                InternalDisconnect(0, 1, cDisconnectReasonTimeout);   // 0x005524e1
                return;
            }
            int cand = mNoDataTimeout - lt;
            int* sel;
            if (cand < minTimeValue) sel = &cand; else sel = &minTimeValue;
            minTimeValue = *sel;
        }
        break;
    case 0:
        if (mConnectAttemptTimeout > 0 && ConnectionAge() > mConnectAttemptTimeout) { // 0x00553a0b
            InternalDisconnect(0, 0, cDisconnectReasonConnectFail);   // 0x005524e1
            if (mHandler == 0) return;
            mHandler->OnConnectComplete(this);
            return;
        }
        {
            __int64 stored = mLastSendTime;
            __int64 d = UdpLibrary::UdpMisc::Clock() - stored;
            int e = (d > 2000000000) ? 2000000000 : (int)d;
            if (e < mUdpManager->mParams.connectAttemptDelay) goto LAB_5539a1;
            packetBuffer[0] = 0;
            packetBuffer[1] = 1;
            int n = UdpLibrary::UdpMisc::PutValue32(packetBuffer + 2, 2); // 0x005525be
            unsigned char* bufPtr = packetBuffer + 2 + n;
            n = UdpLibrary::UdpMisc::PutValue32(bufPtr, mConnectCode);                  bufPtr += n;
            n = UdpLibrary::UdpMisc::PutValue32(bufPtr, mUdpManager->mParams.maxRawPacketSize);        bufPtr += n;
            RawSend(packetBuffer, (int)(bufPtr - packetBuffer)); // 0x00553a60
            int* sel;
            if (mUdpManager->mParams.connectAttemptDelay < minTimeValue) sel = &mUdpManager->mParams.connectAttemptDelay;
            else sel = &minTimeValue;
            minTimeValue = *sel;
        }
        break;
    }
LAB_5539a1:
    if (mUdpManager != 0) {
        __int64 scheduleTime = UdpLibrary::UdpMisc::Clock() + minTimeValue + 5;
        if (mUdpManager->mPriorityQueue != 0) {
            mUdpManager->mPriorityQueue->Add(this, scheduleTime);
        }
    }
}
