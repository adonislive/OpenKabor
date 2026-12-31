#include "CParamFrameTemplate.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005b5c60 CParamFrameTemplate::GetStreamSize (Mac, MMOBUGS EQClasses.h:3189): CParamClass's size (0x005b25a0) + 68, the thirteen
// piece ids and the four overlaps
// 0x005b5c60
int CParamFrameTemplate::GetStreamSize()
{
    return CParamClass::GetStreamSize() + 0x44; // 0x005b25a0
}
