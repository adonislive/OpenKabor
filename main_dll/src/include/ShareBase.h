// ShareBase.h -- the reference-counted base of the pack-file share templates. The same code as eqgfx's and eqgame's ShareBase.h.
// Name: the DLL's own type record .?AVShareBase@@; those of the holders in Share.h and SharedArray.h name it as their base.
#ifndef SHAREBASE_H
#define SHAREBASE_H

class ShareBase {               // vtable 0x1005036c, its one slot pure virtual
public:
    ShareBase() : refCount(0) {}
    virtual ~ShareBase() = 0;
    void decrementReferenceCount() { if (--refCount == 0) delete this; }   // out-of-line copy 0x10009fa0
    int refCount;               // +0x04
};

inline ShareBase::~ShareBase()   // 0x1000a9d0; counts down once more, from 0 to -1, which does nothing
{
    decrementReferenceCount();
}

#endif
