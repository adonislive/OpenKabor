// 0x005b4c90 CParamButtonDrawTemplate::GetStreamSize (Mac, MMOBUGS EQClasses.h:3095): CParamClass's size (0x005b25a0) + 40, the ten ids
#include "CParamButtonDrawTemplate.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CParamButtonDrawTemplate::GetStreamSize()   // 0x005b4c90
{
    return CParamClass::GetStreamSize() + 0x28;   // 0x005b25a0
}
