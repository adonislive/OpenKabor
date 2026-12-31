// PooledLogicalPacket.h -- shared class header. UdpLibrary::PooledLogicalPacket (vtable 0x005e8ee0):
// a LogicalPacket that goes back to its UdpManager's pool. Was PacketHandler.h (the class was
// labelled PacketHandler).
// (the only derived LogicalPacket vtable that
// overrides AddRef / Release, as on eqmac.exe) and (SetData; the ctor 0x0055502a's six stores are
// the 2003 fields at the same offsets); namespace UdpLibrary.
// GetDataPtr / GetDataLen (0x00555022 / 0x00555026) are one copy with SimpleLogicalPacket's and have no source file.
#ifndef POOLEDLOGICALPACKET_H
#define POOLEDLOGICALPACKET_H

#include "LogicalPacket.h"
#include "CXStr.h"
#include "CXRect.h"

namespace UdpLibrary {

class UdpManager;

class PooledLogicalPacket : public LogicalPacket {   // vtable 0x005e8ee0
public:
    PooledLogicalPacket(UdpManager* manager, int len);      // 0x0055502a (as 2003)
    virtual void AddRef() const;                            // 0x005550d1 (jumps to LogicalPacket::AddRef)
    virtual void Release() const;                           // 0x005550d6 (at count 1 hands the packet back to its manager, then LogicalPacket::Release)
    virtual void* GetDataPtr();                             // 0x00555022 -- one copy with SimpleLogicalPacket's; not in the callgraph / no source file yet
    virtual const void* GetDataPtr() const;                 // 0x00555022
    virtual int GetDataLen() const;                         // 0x00555026 -- one copy with SimpleLogicalPacket's; no source file yet
    virtual ~PooledLogicalPacket();                         // 0x00555099 (deleting 0x0055507d)
    void SetData(const void*, int, const void*, int);       // 0x005550f5 (2003: SetData(const void*, int, const void* = nullptr, int = 0))

    void* mData;                                            // +0x08 (2003: uchar *mData; the dtor 0x00555099 deletes it)
    int   mDataLen;                                         // +0x0C
    int   mMaxDataLen;                                      // +0x10
    UdpManager* mUdpManager;                                // +0x14 the ctor stores its first argument; Release hands the packet back to it at count 1; ~UdpManager clears it (2003 type)
    PooledLogicalPacket* mAvailableNext;                    // +0x18
    PooledLogicalPacket* mCreatedNext;                      // +0x1C
};                                                          // 0x20 bytes (2003 adds mCreatedPrev)

}   // namespace UdpLibrary

#endif // POOLEDLOGICALPACKET_H
