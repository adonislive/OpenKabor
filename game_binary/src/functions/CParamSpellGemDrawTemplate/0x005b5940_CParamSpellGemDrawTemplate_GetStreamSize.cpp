#include "CParamSpellGemDrawTemplate.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
// 0x005b5940 CParamSpellGemDrawTemplate::GetStreamSize (Mac, MMOBUGS EQClasses.h:3459): CParamClass's size (0x005b25a0) + 12, the three ids
int CParamSpellGemDrawTemplate::GetStreamSize()   // 0x005b5940
{
    return CParamClass::GetStreamSize() + 0x0C;   // 0x005b25a0
}
