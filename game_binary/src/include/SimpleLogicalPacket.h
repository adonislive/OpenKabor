// SimpleLogicalPacket.h -- shared class header. UdpLibrary::SimpleLogicalPacket (vtable 0x005e8ec4): a
// LogicalPacket with its own heap buffer. Was the empty MemoryBuffer.h (the vtable's label
// was MemoryBuffer).
// (inherits AddRef / Release, as on eqmac.exe; data
// pointer at +8, length at +0xc) and (the ctor 0x00554f78 = the 2003 ctor body; the factory
// 0x0055533e = the 2003 UdpMisc::CreateQuickLogicalPacket); namespace UdpLibrary.
#ifndef SIMPLELOGICALPACKET_H
#define SIMPLELOGICALPACKET_H

#include "LogicalPacket.h"

namespace UdpLibrary {

class SimpleLogicalPacket : public LogicalPacket {   // vtable 0x005e8ec4
public:
    SimpleLogicalPacket(const void*, int);                        // 0x00554f78 (2003: SimpleLogicalPacket(const void *data, int dataLen))
    virtual void* GetDataPtr();                             // 0x00555022 -- one copy with PooledLogicalPacket's (defined in the dtor's file)
    virtual const void* GetDataPtr() const;                 // 0x00555022
    virtual int GetDataLen() const;                         // 0x00555026 -- one copy with PooledLogicalPacket's
    virtual ~SimpleLogicalPacket();                         // 0x00554fea (deleting 0x00554fce)

    void* mData;                                            // +0x08 (2003: uchar *mData)
    int   mDataLen;                                         // +0x0C
};                                                          // 0x10 bytes

}   // namespace UdpLibrary

#endif // SIMPLELOGICALPACKET_H
