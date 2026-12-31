#include "CParamInvSlot.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005be2f0 CParamInvSlot::GetStreamSize (Mac, MMOBUGS EQClasses.h:3237): the CParamControl part's size
// (CParamControl::GetStreamSize 0x005baba0) + 0x10 (EQType, Background and the item offsets)
int CParamInvSlot::GetStreamSize()   // 0x005be2f0
{
    return CParamControl::GetStreamSize() + 0x10;   // 0x005baba0
}
