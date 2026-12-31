
// 0x005556d0 UdpLibrary::FixedLogicalPacket<512>::GetDataLen
// MOV EAX, [ECX+0x208]; RET -- the length just past the 512-byte buffer at +8 (8 + 512 = 0x208).
// UDP: was stub_005556d0::g_0x005556d0 (label PacketBuffer512_getSize).
#include "FixedLogicalPacket.h"

namespace UdpLibrary {

// 0x005556d0
template<> int FixedLogicalPacket<512>::GetDataLen() const {
    return mDataLen;
}

}   // namespace UdpLibrary
