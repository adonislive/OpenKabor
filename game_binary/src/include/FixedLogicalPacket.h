// FixedLogicalPacket.h -- shared class header. UdpLibrary::FixedLogicalPacket<t_quickSize>, a class
// template on UdpLibrary::LogicalPacket (2003 header: template<int t_quickSize> class FixedLogicalPacket : public
// LogicalPacket; eqmac.exe: FixedLogicalPacket<128 / 256 / 512 / 1024>). UDP: eqgame's vtables
// 0x005e8efc / 0x005e8f18 / 0x005e8f34 / 0x005e8f50 = <128> / <256> / <512> / <1024> (
// GetDataLen reads the length just past the N-byte buffer at +8). Members are explicit specializations, one per file
// (decision a). Where eqgame keeps one copy for several of them (identical-code folding), that address's
// file defines each.
// The ctor is inline (2003 header; eqgame inlines it into UdpMisc::CreateQuickLogicalPacket 0x0055533e: base ctor, vptr,
// mDataLen). The dtor is implicit: the compiler emits it (0x005556fa, jmp ~LogicalPacket) and the scalar deleting dtor
// (0x005556de) from the factory's new-expressions -- one copy for all four N in eqgame (compiler_generated.txt).
// No SetDataLen (TAKP's 2002 LogicalPacket has no SetDataLen slot).
#ifndef FIXEDLOGICALPACKET_H
#define FIXEDLOGICALPACKET_H

#include "LogicalPacket.h"
#include <string.h>

namespace UdpLibrary {

template<int t_quickSize> class FixedLogicalPacket : public LogicalPacket {   // vtables <128> 0x005e8efc, <256> 0x005e8f18, <512> 0x005e8f34, <1024> 0x005e8f50
public:
    FixedLogicalPacket(const void* data, int dataLen) { mDataLen = dataLen; if (data != 0) memcpy(mData, data, mDataLen); }   // inline (2003)
    virtual void* GetDataPtr();                 // 0x005556cc -- all four N and the const overload: one copy in eqgame
    virtual const void* GetDataPtr() const;     // 0x005556cc
    virtual int GetDataLen() const;             // <128> 0x005556be, <256> 0x005556c5, <512> 0x005556d0, <1024> 0x005556d7

    unsigned char mData[t_quickSize];           // +0x08
    int mDataLen;                               // +0x08 + t_quickSize
};

}   // namespace UdpLibrary

#endif // FIXEDLOGICALPACKET_H
