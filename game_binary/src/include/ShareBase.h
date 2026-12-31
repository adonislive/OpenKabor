// ShareBase.h -- the reference-counted base of the PackFS share templates.
// Name: eqgame's own RTTI, type descriptor .?AVShareBase@@ (complete-object locator at 0x005e97a4, just before the
// vtable 0x005e97a8); the derived Share<...>::SharedT / SharedArray<...>::SharedT descriptors name it as their base.
// "..\ffcreate2\ff\share.h" (0x00608cc8) is the header the allocation checks of these templates name.
// The vtable's one slot is __purecall 0x005c96ab: the dtor is pure virtual. Its body is inline: 0x004d6a79 expands it
// (stores this vtable, calls 0x004d56cf); the out-of-line copy 0x004d6abb is the one 0x004d6a79's unwind funclet
// 0x005dabe0 jumps to (compiler-generated, compiler_generated.txt).
// refCount +0x04: decrementReferenceCount (inline; name = the source label of its out-of-line copy 0x004d56cf)
// decrements it and deletes through slot 0 at zero -- the speed-optimized PackFS files (0x00567df0, 0x00567f20) expand
// it, the /O1 files (0x004d6a79, 0x004d6abb) call 0x004d56cf.
#ifndef SHAREBASE_H
#define SHAREBASE_H

class ShareBase {   // vtable 0x005e97a8
public:
    ShareBase() : refCount(0) {}   // the derived ctors (0x00567db0, 0x00567ee0) store 0 here, then their fields, then the vtable
    virtual ~ShareBase() = 0;   // inline below; out-of-line copy 0x004d6abb
    void decrementReferenceCount() { if (--refCount == 0) delete this; }   // out-of-line copy 0x004d56cf
    int refCount;               // +0x04
};

inline ShareBase::~ShareBase()
{
    decrementReferenceCount();
}

#endif
