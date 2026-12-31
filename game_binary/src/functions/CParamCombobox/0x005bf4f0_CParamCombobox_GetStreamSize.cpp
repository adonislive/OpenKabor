// 0x005bf4f0 CParamCombobox::GetStreamSize (Mac, MMOBUGS EQClasses.h:3127): CParamControl's size (0x005baba0) + 8 (Button,
// ListHeight) + Choices's (CMemoryStream::GetStringSize 0x005c4c90)
#include "CParamControl.h"
#include "CMemoryStream.h"

#pragma optimize("t", on)
#include "CParamCombobox.h"
int CParamCombobox::GetStreamSize()   // 0x005bf4f0
{
    int baseSize = CParamControl::GetStreamSize(); // 0x005baba0
    baseSize += 8;
    int containerSize = CMemoryStream::GetStringSize(Choices);   // 0x005c4c90
    return baseSize + containerSize;
}
#pragma optimize("", on)
