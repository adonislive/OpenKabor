#include "CParamTabBox.h"
#include "CMemoryStream.h"

// 0x005c06f0 CParamTabBox::GetStreamSize (Mac, MMOBUGS EQClasses.h:3585): CParamControl's size (0x005baba0) + 8 (TabBorderTemplate,
// PageBorderTemplate) + Pages's (CMemoryStream::GetUInt32Size 0x005c4e50)

#pragma optimize("t", on)




// 0x005c06f0
int CParamTabBox::GetStreamSize()
{
    int a = CParamControl::GetStreamSize(); // 0x005baba0
    int s = a + 8;
    return s + CMemoryStream::GetUInt32Size(Pages);   // 0x005c4e50
}
