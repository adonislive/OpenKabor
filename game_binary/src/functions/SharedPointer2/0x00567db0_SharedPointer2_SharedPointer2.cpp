// COMPILE_FLAGS: /O1 /GR
// 0x00567db0 SharedPointer2_SharedPointer2
// Original: MOV EAX,ECX at start, MOV [EAX+4],0 (7B imm32)
// Need pragma_t for MOV vs AND encoding, return this for EAX
// data close-out: the ctor on the header class (was SharedPtr2_t::g_0x00567db0 with the hand
// store of g_0x005e97b8); the base ShareBase's implicit inline ctor store is dropped, the compiler stores only
// ??_7SharedPointer2@@6B@.
// eqgame's RTTI names the class Share<_PackFSData>::SharedT (Share.h)
// SharedPointer2::SharedPointer2(int) (??0SharedPointer2@@QAE@H@Z), vtable ??_7SharedPointer2@@6B@ (0x005e97b8).

#pragma optimize("t", on)


#include "Share.h"

// 0x00567db0
template<>
Share<_PackFSData>::SharedT::SharedT(_PackFSData* pNewT)   // 0x00567db0 (was SharedPointer2::SharedPointer2(int param))
    : field_08(pNewT)
{
}

#pragma optimize("", on)
