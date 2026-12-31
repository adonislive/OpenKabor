// 0x0055533e UdpMisc::CreateQuickLogicalPacket (Mac, PPC, 2003; our earlier name PacketBuffer_createPacketBuffer)
// UDP: the 2003 UdpMisc::CreateQuickLogicalPacket -- a FixedLogicalPacket<N> (inline ctor) for
// up to 1024 bytes, else a SimpleLogicalPacket (ctor 0x00554f78); then both data blocks copied in. The packets were
// built by hand before (operator new, base ctor 0x00554f30, vptr and length stores); the compiler emits the same, plus
// the four FixedLogicalPacket<N> vtables and their implicit dtor 0x005556fa / scalar deleting dtor 0x005556de.
#include "UdpMisc.h"
#include "FixedLogicalPacket.h"
#include "SimpleLogicalPacket.h"
namespace UdpLibrary {   // FixedLogicalPacket<N>::GetDataPtr (all eight, 0x005556cc) inline (pick any) again, in the one object that emits the four vtables -- as the original's template members
template<> inline void* FixedLogicalPacket<128>::GetDataPtr() { return mData; }
template<> inline const void* FixedLogicalPacket<128>::GetDataPtr() const { return mData; }
template<> inline void* FixedLogicalPacket<256>::GetDataPtr() { return mData; }
template<> inline const void* FixedLogicalPacket<256>::GetDataPtr() const { return mData; }
template<> inline void* FixedLogicalPacket<512>::GetDataPtr() { return mData; }
template<> inline const void* FixedLogicalPacket<512>::GetDataPtr() const { return mData; }
template<> inline void* FixedLogicalPacket<1024>::GetDataPtr() { return mData; }
template<> inline const void* FixedLogicalPacket<1024>::GetDataPtr() const { return mData; }
}   // namespace UdpLibrary

// 0x0055533e
UdpLibrary::LogicalPacket* UdpLibrary::UdpMisc::CreateQuickLogicalPacket(const void* data1, int dataSize, const void* data2, int dataSize2)
{
    int totalSize = dataSize + dataSize2;
    LogicalPacket* pkt;

    switch ((totalSize - 1) / 128) {
    case 0:
        pkt = new FixedLogicalPacket<128>(0, totalSize);
        break;
    case 1:
        pkt = new FixedLogicalPacket<256>(0, totalSize);
        break;
    case 2:
    case 3:
        pkt = new FixedLogicalPacket<512>(0, totalSize);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        pkt = new FixedLogicalPacket<1024>(0, totalSize);
        break;
    default:
        pkt = new SimpleLogicalPacket(0, totalSize);  // 0x00554f78
        break;
    }

    void* bufData = pkt->GetDataPtr();
    if (data1) memcpy(bufData, data1, dataSize);
    if (data2) memcpy((char*)bufData + dataSize, data2, dataSize2);
    return pkt;
}
