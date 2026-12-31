
// 0x005baba0 CParamControl::GetStreamSize (Mac, MMOBUGS EQClasses.h:3143): CParamScreenPiece's size (0x005b8820) + 4 (the four style
// flags) + TooltipReference's (CMemoryStream::GetStringSize 0x005c4b40) + 4 (DrawTemplate)


#pragma optimize("t", on)


#include "CParamControl.h"
#include "CMemoryStream.h"
#include "CParamScreenPiece.h"
int CParamControl::GetStreamSize()   // 0x005baba0
{
    int baseSize = CParamScreenPiece::GetStreamSize() + 4; // 0x005b8820
    return baseSize + CMemoryStream::GetStringSize(TooltipReference) + 4;
}
