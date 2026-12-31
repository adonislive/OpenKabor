
// 0x005550f5 PooledLogicalPacket::SetData
extern "C" void* memcpy(void* dest, const void* src, unsigned int count);

#pragma optimize("y", off)

#include "PooledLogicalPacket.h"   // was PacketHandler.h (this is UdpLibrary::PooledLogicalPacket::SetData)
void UdpLibrary::PooledLogicalPacket::SetData(const void* src1, int size1, const void* src2, int size2)   // 0x005550f5
{
    mDataLen = size1 + size2;
    if (src1 != 0) {
        memcpy(mData, src1, size1);
    }
    if (src2 != 0) {
        memcpy((char*)mData + size1, src2, size2);
    }
}
