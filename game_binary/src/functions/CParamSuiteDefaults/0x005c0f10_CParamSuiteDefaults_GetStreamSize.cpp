#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

#include "CParamSuiteDefaults.h"
// 0x005c0f10 CParamSuiteDefaults::GetStreamSize (Mac, MMOBUGS EQClasses.h:3569): CParamClass's size (0x005b25a0) + 28 (the seven ids)
int CParamSuiteDefaults::GetStreamSize()   // 0x005c0f10
{
    return CParamClass::GetStreamSize() + 0x1c;   // 0x005b25a0
}
