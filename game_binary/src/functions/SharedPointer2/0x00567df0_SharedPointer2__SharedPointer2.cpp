// COMPILE_FLAGS: /O1 /GR
struct Ref_4d56cf { void decrementReferenceCount(); };   // 0x004d56cf; definer's declaration (?decrementReferenceCount@Ref_4d56cf@@QAEXXZ)
// 0x00567df0 SharedPointer2_~SharedPointer2
// Pattern: virtual ~Base() declared FIRST -> SDD at vtable[0]
// `delete this` inside ~Base() calls vtable[0] = SDD


struct Inner {
    virtual void destroy(int);
    int refcount;
    void Release() {
        if (--refcount == 0) {
            if (this) destroy(1);
        }
    }
};

struct DecRef {
    void decrementReferenceCount();   // 0x004d56cf; a member function
};

#pragma optimize("t", on)   // (placement): SmartPtr under "t", so its dtor's copy is the binary's (0x00567c90; Inner::Release inlined into it, no longer emitted)
struct SmartPtr {
    Inner* p;
    ~SmartPtr() {
        if (p) p->Release();
    }
};
#pragma optimize("", on)   // back to the file's state after it

struct DecRefHolder {
    DecRef* p;
    ~DecRefHolder() {
        if (p) ((Ref_4d56cf*)(p))->decrementReferenceCount();   // 0x004d56cf
    }
};

struct Container {
    DecRefHolder p0;    // offset 0
    int field_4;        // offset 4
    SmartPtr s1;        // offset 8
    SmartPtr s2;        // offset c
    SmartPtr s3;        // offset 10
};

// data close-out: the dtor on the header class SharedPointer2, base ShareBase (was the local
// SP2 : Base, whose vtable ??_7Base@@6B@ stood in for ShareBase's 0x005e97a8); ShareBase's inline dtor, with its
// decrementReferenceCount expanded, is the tail (stores ??_7ShareBase@@6B@).
// 0x00567dd0 = ??_GSharedT@?$Share@U_PackFSData@@@@UAEPAXI@Z, this file's compiler-generated scalar deleting dtor (compiler_generated.txt)
#include "Share.h"   // eqgame RTTI Share<_PackFSData>::SharedT

#pragma optimize("t", on)

template<>
Share<_PackFSData>::SharedT::~SharedT() {   // 0x00567df0
    Container* c = (Container*)field_08;
    if (c) {
        c->~Container();
        ::operator delete(c);  // 0x005c63b3
    }
}
