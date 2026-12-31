#include "CParamLabel.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005bede0 CParamLabel::GetStreamSize (Mac, MMOBUGS EQClasses.h:3253): CParamControl's size (0x005baba0) + 7 (EQType and the three
// flags)
int CParamLabel::GetStreamSize()   // 0x005bede0
{
    return CParamControl::GetStreamSize() + 7;   // 0x005baba0
}
