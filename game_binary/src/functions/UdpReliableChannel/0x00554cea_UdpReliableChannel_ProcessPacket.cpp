// 0x00554cea UdpReliableChannel::ProcessPacket: mode 0 hands the data on; mode 1 reassembles a large packet in mBigDataPtr.
// All mBigDataPtr reads go through one pointer to the member (v), mBigDataLen / mBigDataTargetLen direct.
#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)
extern "C" void* memcpy(void* dst, const void* src, unsigned int n);

// UdpLibrary::UdpMisc::GetValue32 0x0049eb21 (UdpMisc.h)

#pragma optimize("y", off)

// 0x00554cea
void UdpLibrary::UdpReliableChannel::ProcessPacket(ReliablePacketMode packetType, const unsigned char* packetData, int packetSize)
{
    if (packetType == cReliablePacketModeReliable) {
        mUdpConnection->ProcessCookedPacket(packetData, packetSize); // 0x00552b2b
    } else if (packetType == cReliablePacketModeFragment) {
        char** v = &mBigDataPtr;
        if (*v == 0) {
            mBigDataTargetLen = UdpLibrary::UdpMisc::GetValue32((unsigned char*)(packetData));
            *v = (char*)operator new(mBigDataTargetLen);
            packetData += 4;
            packetSize -= 4;
            mBigDataLen = 0;
        }
        int diff = mBigDataTargetLen - mBigDataLen;
        *(int*)&packetType = diff;  // reuse slot for &diff
        int* p = (packetSize < diff) ? &packetSize : (int*)&packetType;
        int n = *p;
        memcpy(*v + mBigDataLen, packetData, n); // 0x005c6c50
        mBigDataLen += n;
        if (mBigDataTargetLen == mBigDataLen) {
            mUdpConnection->ProcessCookedPacket((unsigned char*)*v, mBigDataLen);
            operator delete(*v);
            mBigDataLen = 0;
            mBigDataTargetLen = 0;
            mBigDataPtr = 0;
        }
    }
}
