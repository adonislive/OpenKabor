// COMPILE_FLAGS: /O2 /GR
// The same code as eqgame 0x00567db0 (functions/SharedPointer2/0x00567db0_SharedPointer2_SharedPointer2.cpp).
// 0x100852e0 Share<_PackFSData>::SharedT::SharedT: makes the holder of an open pack file (vtable 0x100c7814). Its count of users is 0 until a
// Share takes it.

#include "Share.h"

template<>
Share<_PackFSData>::SharedT::SharedT(_PackFSData* pNewT)   // 0x100852e0
    : object(pNewT)
{
}
