// COMPILE_FLAGS: /O1 /GR

// 0x00567ee0 initializeSharedPointerWithData
// Same pattern: pragma_t + return this
// data close-out: SharedArray<_PackFileKey>::SharedT's ctor (eqgame RTTI; SharedArray.h) -- was
// SharedPointer::initializeSharedPointerWithData (SharedPointer's vtable is 0x005e97b0, this stores 0x005e97c0) with a
// local field view and the hand store of g_0x005e97c0. ShareBase's inline ctor stores refCount 0, the mem-initializers
// the two fields, then the compiler stores the vtable (VC6 stores the vptr after the mem-initializers).

#pragma optimize("t", on)
#include "SharedArray.h"

// The T = _PackFileKey member, defined as an explicit specialization (VC6 measured: no explicit instantiation reaches a
// nested class's ctor -- the ctor alone C2909, the nested class alone C2946, the outer class emits nothing).
template<>
SharedArray<_PackFileKey>::SharedT::SharedT(_PackFileKey* aT, int len)   // 0x00567ee0
    : field_08(aT), field_0C(len)
{
}
#pragma optimize("", on)
