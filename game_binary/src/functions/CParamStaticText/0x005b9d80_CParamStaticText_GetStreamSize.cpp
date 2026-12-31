#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CParamStaticText.h"

// 0x005b9d80 CParamStaticText::GetStreamSize (Mac, MMOBUGS EQClasses.h:3538): CParamStaticScreenPiece's size (0x005b98d0) + 3 (the
// three flags)
int CParamStaticText::GetStreamSize()
{
    return CParamStaticScreenPiece::GetStreamSize() + 3;   // 0x005b98d0 (the base-class member, called directly)
}
