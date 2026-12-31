
// 0x005ba530 CParamStaticHeader::GetStreamSize (Mac, MMOBUGS EQClasses.h:3507): CParamStaticScreenPiece's size (0x005b98d0) + 4
// (FrameTemplate) + TextReference's (CMemoryStream::GetStringSize 0x005c4b40) + TextColor's



#pragma optimize("t", on)
#include "CParamStaticHeader.h"
#include "CMemoryStream.h"
int CParamStaticHeader::GetStreamSize()   // 0x005ba530
{
    int total = CParamStaticScreenPiece::GetStreamSize();   // 0x005b98d0 (the base-class member, called directly)
    total += 4;
    total += CMemoryStream::GetStringSize(TextReference);
    total += TextColor.GetStreamSize();
    return total;
}
#pragma optimize("", on)
