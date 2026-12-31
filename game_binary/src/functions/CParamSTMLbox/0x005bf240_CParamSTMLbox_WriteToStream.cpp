class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
// 0x005bf240 CParamSTMLbox::WriteToStream (Mac, MMOBUGS EQClasses.h:3557): CParamControl's part (0x005bac70);
// then GetStreamSize 0x005bf210

#pragma optimize("t", on)


#include "CParamSTMLbox.h"
void CParamSTMLbox::WriteToStream(CMemoryStream& stream)   // 0x005bf240
{
    CMemoryStream* arg = &stream;
    CParamControl::WriteToStream(*arg);   // 0x005bac70 (the base-class member, called directly)
    CParamSTMLbox::GetStreamSize(); // 0x005bf210
}
