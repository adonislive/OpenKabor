#include "CParamControl.h"
#include "CMemoryStream.h"

// 0x005bfae0 CParamPage::GetStreamSize (Mac, MMOBUGS EQClasses.h:3300): CParamControl's size (0x005baba0) + TabText's
// (CMemoryStream::GetStringSize 0x005c4b40) + TabTextColor's + TabTextActiveColor's (CParamRGB::GetStreamSize 0x005b26e0) + 8 (TabIcon, TabIconActive) + Pieces's
// (CMemoryStream::GetUInt32Size 0x005c4e50)

#pragma optimize("t", on)
#include "CParamPage.h"
int CParamPage::GetStreamSize()   // 0x005bfae0
{
    int total = CParamControl::GetStreamSize(); // 0x005baba0
    total += CMemoryStream::GetStringSize(TabText);   // 0x005c4b40
    total += TabTextColor.GetStreamSize();   // CParamRGB::GetStreamSize 0x005b26e0
    total += TabTextActiveColor.GetStreamSize() + 8;   // 0x005b26e0
    total += CMemoryStream::GetUInt32Size(Pieces);   // 0x005c4e50
    return total;
}
#pragma optimize("", on)
