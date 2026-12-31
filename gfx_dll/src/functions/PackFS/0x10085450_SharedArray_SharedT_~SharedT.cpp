// COMPILE_FLAGS: /O2 /GR
// The same code as eqgame 0x00567f20 (functions/SharedPointer/0x00567f20_DestroyResourceAndDecrementRefCount.cpp).
// 0x10085450 SharedArray<_PackFileKey>::SharedT::~SharedT: frees the array, then the counted base.
// The compiler makes 0x10085430, its deleting destructor, in this file too.

// 0x100b975d, declared as in the library's <new>: it throws nothing, so the compiler makes no exception state for it
void __cdecl operator delete(void *) throw();
#include "SharedArray.h"

template<>
SharedArray<_PackFileKey>::SharedT::~SharedT()   // 0x10085450
{
    ::operator delete(array);  // 0x100b975d
}
