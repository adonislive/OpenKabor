#include "CParamScreen.h"
#include "CMemoryStream.h"

// 0x005c0ac0 CParamScreen::GetStreamSize (Mac, MMOBUGS EQClasses.h:3347): CParamControl's size (0x005baba0) + 4 (the four style
// flags) + Pieces's (CMemoryStream::GetUInt32Size 0x005c4e50)

#pragma optimize("t", on)




// 0x005c0ac0
int CParamScreen::GetStreamSize()
{
    int a = CParamControl::GetStreamSize(); // 0x005baba0
    int s = a + 4;
    return s + CMemoryStream::GetUInt32Size(Pieces);   // 0x005c4e50
}
