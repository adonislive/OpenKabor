
// 0x00554f30 UdpLibrary::LogicalPacket::LogicalPacket (label was initializeBaseObject_constructor)
// UDP: was BaseObj_t::g_0x00554f30, a hand-written store of the vtable literal 0x5e8ea8 and
// refCount = 1; on the header now, the compiler stores ??_7LogicalPacket@UdpLibrary@@6B@ itself. Called by the
// SimpleLogicalPacket ctor 0x00554f78 and the PooledLogicalPacket ctor 0x0055502a.
#include "LogicalPacket.h"

// 0x00554f30
UdpLibrary::LogicalPacket::LogicalPacket() {
    mRefCount = 1;
}
