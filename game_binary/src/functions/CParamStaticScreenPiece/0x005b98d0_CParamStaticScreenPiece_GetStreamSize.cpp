#include "CParamScreenPiece.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)




#include "CParamStaticScreenPiece.h"
// 0x005b98d0 CParamStaticScreenPiece::GetStreamSize (Mac, MMOBUGS EQClasses.h:3522): CParamScreenPiece's size (0x005b8820) + 1 (AutoDraw)
int CParamStaticScreenPiece::GetStreamSize()
{
    return CParamScreenPiece::GetStreamSize() + 1; // 0x005b8820
}
