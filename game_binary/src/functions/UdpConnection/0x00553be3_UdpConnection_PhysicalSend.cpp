// 0x00553be3 PhysicalSend: up to two encrypt passes (mEncryptMethod[i] / mEncryptFunction[i], into the manager's
// mSendCryptBuffer[i]), then the CRC (mCrcBytes bytes, seeded by mEncryptCode), then RawSend.
#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)

#include <string.h>  // memcpy (the real C runtime header)
// UdpLibrary::UdpMisc::Crc32 0x00555243 (UdpMisc.h)
// UdpLibrary::UdpMisc::PutValue32 0x005525be (UdpMisc.h)
// UdpLibrary::UdpMisc::PutValue24 0x00553d1b (UdpMisc.h)

#pragma optimize("y", off)
#pragma optimize("a", off)
// 0x00553be3
void UdpLibrary::UdpConnection::PhysicalSend(const unsigned char* packetData, int packetSize)
{
    if (mUdpManager != 0) {
        int m = mStatus;
        if (m == 1 || m == 3) {
            const unsigned char* source = packetData;
            unsigned char* destBuf;
            int len = packetSize;
            int i = 0;

            do {
                if (mEncryptMethod[i] != 0) {
                    destBuf = (unsigned char*)mUdpManager->mSendCryptBuffer[i];
                    *destBuf = *source;
                    destBuf++;
                    if (*source == 0) {
                        *destBuf = source[1];
                        destBuf++;
                        source += 2;
                        destBuf += (this->*mEncryptFunction[i])(destBuf, source, len - 2);
                    } else {
                        source += 1;
                        destBuf += (this->*mEncryptFunction[i])(destBuf, source, len - 1);
                    }
                    source = (unsigned char*)mUdpManager->mSendCryptBuffer[i];
                    len = destBuf - source;
                }
                i++;
            } while (i != 2);

            if (mCrcBytes > 0) {
                if (source == packetData) {
                    memcpy((unsigned char*)mUdpManager->mSendCryptBuffer[0], source, len);  // 0x005c6c50
                    source = (unsigned char*)mUdpManager->mSendCryptBuffer[0];
                }
                unsigned int checksum = (unsigned int)UdpLibrary::UdpMisc::Crc32(source, len, mEncryptCode);   // 0x00555243
                destBuf = len + (unsigned char*)source;
                switch (mCrcBytes) {
                    case 1:
                        *destBuf = (unsigned char)checksum;
                        break;
                    case 2: {
                        unsigned short w = (unsigned short)checksum;
                        unsigned char* p = destBuf;
                        *p++ = (unsigned char)(w >> 8);
                        *p = (unsigned char)w;
                        break;
                    }
                    case 3:
                        UdpLibrary::UdpMisc::PutValue24(destBuf, (int)(checksum & 0xffffff));
                        break;
                    case 4:
                        UdpLibrary::UdpMisc::PutValue32(destBuf, (int)checksum);
                        break;
                }
                len += mCrcBytes;
            }
            RawSend(source, len); // 0x00553a60
        }
    }
}
#pragma optimize("", on)
