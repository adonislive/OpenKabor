#include <string.h>  // memcpy (the real C runtime header)
// UDP: was the local struct MemoryBuffer on MemBuf_base; this is
// UdpLibrary::SimpleLogicalPacket::SimpleLogicalPacket -- the 2003 body (mDataLen = dataLen; mData = new; if (data) memcpy).
#include "SimpleLogicalPacket.h"

// 0x00554f78 UdpLibrary::SimpleLogicalPacket::SimpleLogicalPacket (label was MemoryBuffer_initializeMemoryBuffer)
UdpLibrary::SimpleLogicalPacket::SimpleLogicalPacket(const void* src, int sz)
{
    mDataLen = sz;
    mData = ::operator new(sz);  // 0x005c675d
    if (src)
        memcpy(mData, src, mDataLen);  // 0x005c6c50
}
