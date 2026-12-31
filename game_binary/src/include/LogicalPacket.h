// LogicalPacket.h -- shared class header. UdpLibrary::LogicalPacket, the base class of vtable
// 0x005e8ea8 (7 slots). Was a placeholder header named for this vtable's address.
// Named from the UDP library (eqgame's slot layout vs eqmac.exe's LogicalPacket vtable; three pure data slots; AddRef 0x00554f63 byte-identical to
// the 2003 source's LogicalPacket::AddRef); namespace UdpLibrary.
// Derived: PooledLogicalPacket (vtable 0x005e8ee0; PooledLogicalPacket.h), SimpleLogicalPacket (vtable 0x005e8ec4;
// SimpleLogicalPacket.h), FixedLogicalPacket<N> (FixedLogicalPacket.h).
// Virtuals declared in eqgame's slot order (AddRef 0x00554f63, Release 0x00554f67, GetDataPtr / GetDataPtr
// const / GetDataLen pure, IsInternalPacket 0x0043764e, then the dtor).
#ifndef LOGICALPACKET_H
#define LOGICALPACKET_H

namespace UdpLibrary {

class LogicalPacket {   // vtable 0x005e8ea8
public:
    LogicalPacket() throw();                                        // ctor 0x00554f30
    // The virtuals in eqgame's slot order: the dtor in slot 6, as Release
    // 0x00554f67's `delete this` (call [vtable+0x18]) needs.
    virtual void AddRef() const;                            // slot 0: 0x00554f63
    virtual void Release() const;                           // slot 1: 0x00554f67
    virtual void* GetDataPtr() = 0;                         // slot 3: _purecall (VC6 puts overloaded virtuals in reverse order: a call
    virtual const void* GetDataPtr() const = 0;             // slot 2: _purecall  on a LogicalPacket* uses +0xC, on a const one +8)
    virtual int GetDataLen() const = 0;                     // slot 4: _purecall
    virtual bool IsInternalPacket() const;                  // slot 5: 0x0043764e (a shared "return 0" -- one copy with game code)
    virtual ~LogicalPacket() throw();                       // slot 6: 0x00554f5c (deleting 0x00554f40); throw() as in the original match of the derived dtor 0x00555099 (without it 0x00555099 compiles to 60 B, not 56 B)

    mutable int mRefCount;                                  // +0x04 the reference count: the ctor sets 1, AddRef adds 1, Release subtracts 1 and deletes at 0, PooledLogicalPacket::Release returns the packet to its pool at 1 (mutable: AddRef / Release are const, as in 2003)
};                                                          // 0x08 bytes

}   // namespace UdpLibrary

#endif // LOGICALPACKET_H
