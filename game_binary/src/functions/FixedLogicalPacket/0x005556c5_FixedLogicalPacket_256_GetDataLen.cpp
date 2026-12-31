
// 0x005556c5 UdpLibrary::FixedLogicalPacket<256>::GetDataLen
// MOV EAX, [ECX+0x108]; RET -- the length just past the 256-byte buffer at +8 (8 + 256 = 0x108).
// UDP: was PacketHandler::getter_0x108.
#include "FixedLogicalPacket.h"

namespace UdpLibrary {

// 0x005556c5
template<> int FixedLogicalPacket<256>::GetDataLen() const {
    return mDataLen;
}

}   // namespace UdpLibrary
