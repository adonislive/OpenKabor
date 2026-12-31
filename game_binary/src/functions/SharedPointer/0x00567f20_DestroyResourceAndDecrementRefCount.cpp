// COMPILE_FLAGS: /O1 /GR
// 0x00567f20 DestroyResourceAndDecrementRefCount
// data close-out: SharedArray<_PackFileKey>::SharedT's dtor (eqgame RTTI; SharedArray.h) -- was the
// local ResData::DecRef with the two vtable addresses stored as literal constants (0x005e97c0, 0x005e97a8) and the
// release through a pointer-to-member stand-in. The compiler stores ??_7SharedT@?$SharedArray@U_PackFileKey@@@@6B@,
// then ShareBase's inline dtor stores ??_7ShareBase@@6B@ and expands decrementReferenceCount (speed-optimized file).
// operator delete declared throw() as VC6 <new> does (as 0x00567420), so the base needs no unwind state (the original has
// no EH frame).
// 0x00567f00 = ??_GSharedT@?$SharedArray@U_PackFileKey@@@@UAEPAXI@Z, this file's compiler-generated scalar deleting dtor (compiler_generated.txt)

void __cdecl operator delete(void *) throw();   // 0x005c63b3 ??3@YAXPAX@Z -- as VC6 <new> declares it (_THROW0())
#pragma optimize("t", on)
#include "SharedArray.h"

template<>
SharedArray<_PackFileKey>::SharedT::~SharedT()   // 0x00567f20
{
    ::operator delete(field_08);  // 0x005c63b3
}

#pragma optimize("", on)
