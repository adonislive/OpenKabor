#include "CParamGaugeDrawTemplate.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005b5400 CParamGaugeDrawTemplate::GetStreamSize (Mac, MMOBUGS EQClasses.h:3221): CParamClass's size (0x005b25a0) + 24, the six ids
int CParamGaugeDrawTemplate::GetStreamSize()   // 0x005b5400
{
    return CParamClass::GetStreamSize() + 0x18;   // 0x005b25a0
}
