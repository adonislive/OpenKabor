
// 0x0055502a UdpLibrary::PooledLogicalPacket::PooledLogicalPacket (label was PacketHandler_PacketHandler)
// Constructor with __EH_prolog SEH, member function, 2 stack params (RET 8)
// Calls: the base ctor LogicalPacket::LogicalPacket 0x00554f30, operator new
// UDP: was the local struct PacketHandler on PH_Base_ct; on the header now. The six stores are the
// 2003 PooledLogicalPacket fields at the same offsets (mUdpManager +0x14, mMaxDataLen +0x10, mData +0x08, mDataLen +0x0c,
// mAvailableNext +0x18, mCreatedNext +0x1c); statement order as the matched stand-in had it.
#include "PooledLogicalPacket.h"

// 0x0055502a
UdpLibrary::PooledLogicalPacket::PooledLogicalPacket(UdpManager* p1, int p2)
{
    mUdpManager = p1;
    mMaxDataLen = p2;
    mData = ::operator new(p2);
    mDataLen = 0;
    mAvailableNext = 0;
    mCreatedNext = 0;
}
