#include "CParamClass.h"

// 0x005b2c20 CParamTextureInfo::GetStreamSize (Mac, MMOBUGS EQClasses.h:3600): CParamClass's stream size
// (CParamClass::GetStreamSize 0x005b25a0) plus Size's (CParamSize::GetStreamSize 0x005b2940)

#include "CParamTextureInfo.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CParamTextureInfo::GetStreamSize()   // 0x005b2c20
{
    int base = CParamClass::GetStreamSize(); // 0x005b25a0
    return base + Size.GetStreamSize();
}
