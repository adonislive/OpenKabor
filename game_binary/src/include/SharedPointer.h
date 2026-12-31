// SharedPointer.h -- shared class header.
// No base found (the ctor 0x00567370 calls no known class ctor); vtable 0x005e97b0.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef SHAREDPOINTER_H
#define SHAREDPOINTER_H

#include "CXStr.h"
#include "CXRect.h"
#include "ShareBase.h"

// Base ShareBase (masked-bytes work): the dtor 0x00567420 stores this vtable and then expands ~ShareBase
// (ShareBase's vtable 0x005e97a8, its out-of-line copy 0x004d6abb on the unwind) -- the dtor's former stand-in SP was on it.
class SharedPointer : public ShareBase {   // vtable 0x005e97b0
public:
    virtual ~SharedPointer();                         // slot 0: 0x00567420
    void decrementReferenceCount();                                           // 0x00567c90
    void* field_08;                                   // +0x08 the dtor's tree node (name from the dtor's former stand-in SP)
    // it is SharedArray<_PackFileKey>::SharedT's ctor (SharedArray.h)
};

#endif // SHAREDPOINTER_H
