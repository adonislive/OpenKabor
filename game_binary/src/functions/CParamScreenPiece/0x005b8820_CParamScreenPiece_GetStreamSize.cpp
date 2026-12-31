
// 0x005b8820 CParamScreenPiece::GetStreamSize (Mac, MMOBUGS EQClasses.h:3363): CParamClass's size (0x005b25a0) + the sizes of ScreenID
// (CMemoryStream::GetStringSize 0x005c4b40), Font and RelativePosition (5), Location, Size, the five flags and four offsets (21), Text
// and TextColor



#pragma optimize("t", on)
#include "CParamScreenPiece.h"
#include "CMemoryStream.h"
#include "CParamClass.h"
int CParamScreenPiece::GetStreamSize()   // 0x005b8820
{
    int size = CParamClass::GetStreamSize(); // 0x005b25a0
    size += CMemoryStream::GetStringSize(ScreenID) + 5;
    size += Location.GetStreamSize();
    size += Size.GetStreamSize() + 0x15;
    size += CMemoryStream::GetStringSize(Text);
    size += TextColor.GetStreamSize();
    return size;
}
