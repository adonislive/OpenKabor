#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include <string.h>  // memcpy (the real C runtime header)
#include "UdpMisc.h"
// 0x00553d39 UdpConnection::BufferedSend
// member function, this=ESI, RET 16, /Os base
// calls: FlushMultiBuffer (x3), UdpMisc::Clock, ScheduleTimeNow, memcpy (x4), PhysicalSend
//
// Adds a small piece to the multi-buffer (packet type 3, one size byte per piece) or sends a large one directly via PhysicalSend.


// 0x00553d39
void UdpLibrary::UdpConnection::BufferedSend(const unsigned char* header, int headerLen, const unsigned char* data, int dataLen)
{
    if (mUdpManager) {
        int bufferUsed = mMultiBufferPtr - mMultiBufferData;
        int totalLen = headerLen + dataLen;

        if (totalLen <= 0xff && totalLen + 3 <= mUdpManager->mParams.maxDataHoldSize) {
            // Small path — accumulate into multi-buffer
            if (totalLen + bufferUsed + 1 > (mMaxRawPacketSize - mEncryptExpansionBytes) - mCrcBytes) {
                FlushMultiBuffer();
                bufferUsed = 0;
            }
            if (bufferUsed == 0) {
                *mMultiBufferPtr = 0;
                ++mMultiBufferPtr;
                *mMultiBufferPtr = 3;
                ++mMultiBufferPtr;
                mDataHoldTime = UdpLibrary::UdpMisc::Clock();
                ScheduleTimeNow();
            }
            *mMultiBufferPtr = (char)totalLen;
            ++mMultiBufferPtr;
            memcpy(mMultiBufferPtr, header, headerLen);  // 0x005c6c50
            mMultiBufferPtr += headerLen;
            if (data) {
                memcpy(mMultiBufferPtr, data, dataLen);  // 0x005c6c50
                mMultiBufferPtr += dataLen;
            }
            if (mMultiBufferPtr - mMultiBufferData >= mUdpManager->mParams.maxDataHoldSize) {
                FlushMultiBuffer();
            }
        } else {
            // Large path — send directly
            if (bufferUsed > 2) {
                FlushMultiBuffer();
            }
            if (data) {
                memcpy(mMultiBufferData, header, headerLen);  // 0x005c6c50
                memcpy(mMultiBufferData + headerLen, data, dataLen);  // 0x005c6c50
                PhysicalSend((unsigned char*)mMultiBufferData, totalLen);
            } else {
                PhysicalSend(header, headerLen); // 0x00553be3
            }
        }
    }
}
