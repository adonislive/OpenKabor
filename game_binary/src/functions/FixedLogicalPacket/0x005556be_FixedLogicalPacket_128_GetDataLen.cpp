
// 0x005556be UdpLibrary::FixedLogicalPacket<128>::GetDataLen
// MOV EAX, [ECX+0x88]; RET -- the length just past the 128-byte buffer at +8 (8 + 128 = 0x88).
// UDP: was stub_005556be_t::g_0x005556be (label getter_0x88; PacketQueue folder).
#include "FixedLogicalPacket.h"

namespace UdpLibrary {

// 0x005556be
template<> int FixedLogicalPacket<128>::GetDataLen() const {
    return mDataLen;
}

}   // namespace UdpLibrary
