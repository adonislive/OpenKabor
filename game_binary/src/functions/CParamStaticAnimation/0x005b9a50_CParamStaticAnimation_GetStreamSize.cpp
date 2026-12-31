#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

#include "CParamStaticAnimation.h"
// 0x005b9a50 CParamStaticAnimation::GetStreamSize (Mac, MMOBUGS EQClasses.h:3475): CParamStaticScreenPiece's size (0x005b98d0) + 4
// (Animation). CParamStaticFrame::GetStreamSize 0x005b9a50 (MMOBUGS EQClasses.h:3491) is the same code, folded (below)
// 0x005b9a50
int CParamStaticAnimation::GetStreamSize()
{
    return CParamStaticScreenPiece::GetStreamSize() + 4;   // 0x005b98d0 (the base-class member, called directly)
}

#include "CParamStaticFrame.h"
int CParamStaticFrame::GetStreamSize()   // CParamStaticFrame vtable 0x005eb9b4 slot 1 = 0x005b9a50: the same code, folded (compiler_generated.txt fold line)
{
    return CParamStaticScreenPiece::GetStreamSize() + 4;   // 0x005b98d0 (the base-class member, called directly)
}
