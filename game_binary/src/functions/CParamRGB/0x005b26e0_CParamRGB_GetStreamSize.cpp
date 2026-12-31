#include "CParamClass.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "EQMisc.h"

// 0x005b26e0 CParamRGB::GetStreamSize (Mac, MMOBUGS EQClasses.h:3332): CParamClass's stream size (CParamClass::GetStreamSize 0x005b25a0)
// plus 0x10 for Alpha, R, G, B
#include "CParamRGB.h"
// 0x005b26e0
int CParamRGB::GetStreamSize() { return CParamClass::GetStreamSize() + 0x10; } // 0x005b25a0
