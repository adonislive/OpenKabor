// COMPILE_FLAGS: /O2 /GR
// 0x10085320 Share<_PackFSData>::SharedT::~SharedT: destroys the open pack file it holds, then the counted base.
// The same code as eqgame 0x00567df0 (functions/SharedPointer2/0x00567df0_SharedPointer2__SharedPointer2.cpp).
// The compiler makes 0x10085300, its deleting destructor, in this file too.
#include "_PackFSData.h"

// Depth 2: the count-down is expanded in the own copies of this destructor and of ~SharedString (both 0x10085270), and called where they
// are themselves expanded inside another destructor.
#pragma inline_depth(2)
template<>
inline SharedArray<char>::~SharedArray()
{
    if (shared)
        shared->decrementReferenceCount();   // 0x1002a3d0
}
#pragma inline_depth()

template<>
Share<_PackFSData>::SharedT::~SharedT()   // 0x10085320
{
    delete object;
}
