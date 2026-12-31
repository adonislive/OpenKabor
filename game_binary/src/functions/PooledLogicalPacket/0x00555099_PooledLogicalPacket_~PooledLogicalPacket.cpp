#include "PooledLogicalPacket.h"  // was PacketHandler.h (the class is UdpLibrary::PooledLogicalPacket)
// 0x00555099 UdpLibrary::PooledLogicalPacket::~PooledLogicalPacket
// (was on the local Base_555099; the base is now the header's UdpLibrary::LogicalPacket, its dtor 0x00554f5c declared throw() there)

// 0x00555099
UdpLibrary::PooledLogicalPacket::~PooledLogicalPacket()  // on the header
{
    delete mData;  // +0x08
}
