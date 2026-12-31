
// 0x00554fea UdpLibrary::SimpleLogicalPacket::~SimpleLogicalPacket (label was MemoryBuffer_cleanupAndSetVtable)
// UDP: was g_0x00554fea::~g_0x00554fea on a local g_0x00554f5c base (whose dtor is 0x00554f5c =
// LogicalPacket::~LogicalPacket); 2003: ~SimpleLogicalPacket() { delete[] mData; }. This file also defines the two getters
// at 0x00555022 / 0x00555026 (no callgraph entry of their own) -- SimpleLogicalPacket's, and PooledLogicalPacket's, which
// are the same code (eqgame's vtables 0x005e8ec4 and 0x005e8ee0 point slots 2-4 at the same two functions).
#include "SimpleLogicalPacket.h"
#include "PooledLogicalPacket.h"

// 0x00554fea
UdpLibrary::SimpleLogicalPacket::~SimpleLogicalPacket()
{
    ::operator delete(mData);
}

// 0x00555022 / 0x00555026 (no source files of their own)
void* UdpLibrary::SimpleLogicalPacket::GetDataPtr()
{
    return mData;
}

const void* UdpLibrary::SimpleLogicalPacket::GetDataPtr() const
{
    return mData;
}

int UdpLibrary::SimpleLogicalPacket::GetDataLen() const
{
    return mDataLen;
}

// the same code, folded: PooledLogicalPacket's getters (mData +8, mDataLen +0xc as well)
void* UdpLibrary::PooledLogicalPacket::GetDataPtr() { return mData; }
const void* UdpLibrary::PooledLogicalPacket::GetDataPtr() const { return mData; }
int UdpLibrary::PooledLogicalPacket::GetDataLen() const { return mDataLen; }
