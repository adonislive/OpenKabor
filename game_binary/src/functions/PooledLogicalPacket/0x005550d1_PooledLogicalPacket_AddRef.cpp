
// 0x005550d1 UdpLibrary::PooledLogicalPacket::AddRef (Mac, PPC, 2003): a jump to LogicalPacket::AddRef 0x00554f63
// UDP: was PacketHandler_5550d1::AddRef on a local Base_5550d1; slot 0 of the PooledLogicalPacket
// vtable 0x005e8ee0; on the header now.
#include "PooledLogicalPacket.h"

// 0x005550d1 - compiles to JMP LogicalPacket::AddRef
void UdpLibrary::PooledLogicalPacket::AddRef() const
{
    LogicalPacket::AddRef();
}
