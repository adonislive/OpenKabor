// 0x00452dd9 EQ_LoadingS_Activate
// Mac (__ZN11EQ_LoadingS8ActivateEv), PPC (Activate__11EQ_LoadingSFv) and MMOBUGS's class (EQClasses.h:5402) name it as
// our code does; the file was named EQ_LoadingS_dtor_next, after its place behind the destructor.
// Member function, ECX=this, RET 0 (no stack args), void return. 16 bytes.
// Slot 1 of the EQ_LoadingS overlay vtable @ .rdata 0x005e77c4 -- same slot as the
// solved twins EQ_Guide::Activate (0x0044d7b8) and EQ_ItemData::Activate (0x0044fdb4).
// Twin signature statement: Active = 1;
// c2 stores 0 into a 16-bit member as `and word ptr [ecx+off], 0` (8B, beats mov imm16 at 9B).


#include "EQ_LoadingS.h"
// 0x00452dd9
void EQ_LoadingS::Activate()   // 0x00452dd9 (EQ_Overlay slot 1)
{
    Unknown0B8 = 0;
    Active = 1;
}
