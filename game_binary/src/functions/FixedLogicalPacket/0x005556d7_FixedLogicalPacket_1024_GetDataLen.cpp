
// 0x005556d7 UdpLibrary::FixedLogicalPacket<1024>::GetDataLen
// MOV EAX, [ECX+0x408]; RET -- the length just past the 1024-byte buffer at +8 (8 + 1024 = 0x408).
// UDP: was stub_005556d7::g_0x005556d7 (label PacketBuffer1024_getSize).
#include "FixedLogicalPacket.h"

namespace UdpLibrary {

// 0x005556d7
template<> int FixedLogicalPacket<1024>::GetDataLen() const {
    return mDataLen;
}

}   // namespace UdpLibrary
