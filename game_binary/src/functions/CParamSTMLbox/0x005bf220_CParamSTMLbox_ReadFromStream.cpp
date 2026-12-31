class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
// 0x005bf220 CParamSTMLbox::ReadFromStream (Mac, MMOBUGS EQClasses.h:3556): CParamControl's part (0x005babd0);
// then GetStreamSize 0x005bf210

#pragma optimize("t", on)


#include "CParamSTMLbox.h"
void CParamSTMLbox::ReadFromStream(CMemoryStream& stream)   // 0x005bf220
{
    CMemoryStream* arg = &stream;
    CParamControl::ReadFromStream(*arg);   // 0x005babd0 (the base-class member, called directly)
    CParamSTMLbox::GetStreamSize(); // 0x005bf210
}
