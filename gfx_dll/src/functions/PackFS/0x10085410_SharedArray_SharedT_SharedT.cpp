// COMPILE_FLAGS: /O2 /GR
// The same code as eqgame 0x00567ee0 (functions/SharedPointer/0x00567ee0_initializeSharedPointerWithData.cpp).
// 0x10085410 SharedArray<_PackFileKey>::SharedT::SharedT: makes the holder of an array and its length (vtable 0x100c781c). Its count of users
// is 0 until a SharedArray takes it.

#include "SharedArray.h"

template<>
SharedArray<_PackFileKey>::SharedT::SharedT(_PackFileKey* aT, int len)   // 0x10085410
    : array(aT), arrayLength(len)
{
}
