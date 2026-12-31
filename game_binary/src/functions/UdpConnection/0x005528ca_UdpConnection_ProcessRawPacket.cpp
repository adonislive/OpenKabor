#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"
#include "UdpConnectionHandler.h"
// 0x005528ca UdpConnection::ProcessRawPacket (Mac, 2003; our earlier name processNetworkPacket)
// The decrypt loop is an INDEX loop over three parallel arrays:
//   mEncryptMethod[i]                    (this+0x108)    -> original `cmp [eax-0x54],0`
//   mDecryptFunction[i]                  (this+0x15c)    -> original IV in EAX, `call [eax]`
//   mUdpManager->mReceiveCryptBuffer[i]  (manager+0x218)
// UdpLibrary::UdpMisc::Crc32 0x00555243 (UdpMisc.h)
// UdpLibrary::UdpMisc::GetValue32 0x0049eb21 (UdpMisc.h)
// UdpLibrary::UdpMisc::GetValue24 0x00552ad4 (UdpMisc.h)



#include "UdpConnection.h"
// 0x005528ca
void UdpLibrary::UdpConnection::ProcessRawPacket(const UdpManager::PacketHistoryEntry* e)
{
    unsigned char* ptr;
    unsigned char* buffer;
    int value;
    unsigned int packetValue;
    int length;
    int checkVal;
    int cryptIndex;

    if (mUdpManager != 0) {
        __int64 ts = UdpLibrary::UdpMisc::Clock();
        mTotalPacketsReceived += 1;
        mLastReceiveTime = ts;
        mTotalBytesReceived += e->mLen;
        value = ExpireReceiveBin(); // 0x00553b62
        mLastReceiveBin = value;
        mReceiveBin[value % 0x28] += e->mLen;
        mIncomingBytesLastSecond += e->mLen;

        if (*e->mBuffer != 0 || (e->mBuffer)[1] != 6) {
            ScheduleTimeNow();
            int len = e->mLen;
            if (len >= 1) {
                if (*e->mBuffer == 0 && ((e->mBuffer)[1] == 1 || (e->mBuffer)[1] == 2 || (e->mBuffer)[1] == 0x1d)) {
                    ProcessCookedPacket(e->mBuffer, len);
                } else {
                    if (mStatus == 0) return;
                    value = mCrcBytes;
                    buffer = e->mBuffer;
                    length = e->mLen;
                    if (value > 0) {
                        if (length < value) return;
                        ptr = buffer + (length - value);
                        checkVal = UdpLibrary::UdpMisc::Crc32(buffer, length - value, mEncryptCode);
                        value = mCrcBytes;
                        packetValue = 0;
                        switch (value) {
                        case 1:
                            checkVal = checkVal & 0xff;
                            packetValue = *ptr;
                            break;
                        case 2:
                            packetValue = (unsigned short)((ptr[0] << 8) | ptr[1]);
                            checkVal = checkVal & 0xffff;
                            break;
                        case 3:
                            packetValue = UdpLibrary::UdpMisc::GetValue24(ptr);
                            checkVal = checkVal & 0xffffff;
                            break;
                        case 4:
                            packetValue = UdpLibrary::UdpMisc::GetValue32(ptr);
                            break;
                        }
                        if ((int)packetValue != checkVal) {
                            mCrcRejectedPackets += 1;
                            mUdpManager->mCrcRejectedPackets += 1;
                            if (mHandler == 0) return;
                            mHandler->OnCrcReject(this, e->mBuffer, e->mLen);
                            return;
                        }
                        length -= mCrcBytes;
                    }
                    cryptIndex = 1;
                    do {
                        if (mEncryptMethod[cryptIndex] != 0) {
                            ptr = (unsigned char*)mUdpManager->mReceiveCryptBuffer[cryptIndex];
                            *ptr = *buffer;
                            ptr = ptr + 1;
                            if (*buffer == 0) {
                                if (length < 2) return;
                                *ptr = buffer[1];
                                ptr = ptr + 1;
                                value = (this->*mDecryptFunction[cryptIndex])(ptr, buffer + 2, length - 2);
                                ptr = ptr + value;
                            } else {
                                value = (this->*mDecryptFunction[cryptIndex])(ptr, buffer + 1, length - 1);
                                ptr = ptr + value;
                            }
                            buffer = (unsigned char*)mUdpManager->mReceiveCryptBuffer[cryptIndex];
                            length = ptr - buffer;
                        }
                        cryptIndex -= 1;
                    } while (cryptIndex >= 0);
                    ProcessCookedPacket(buffer, length);
                }
            }
        }
    }
}
