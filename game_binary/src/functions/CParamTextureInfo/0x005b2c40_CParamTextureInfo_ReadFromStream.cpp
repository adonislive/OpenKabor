class CMemoryStream;   // the virtual stream parameter (CXMLData.h)

// 0x005b2c40 CParamTextureInfo::ReadFromStream (Mac, MMOBUGS EQClasses.h:3603): reads the CParamClass part
// (CParamClass::ReadFromStream 0x005b25c0) and Size (CParamSize::ReadFromStream 0x005b2950), then calls GetStreamSize 0x005b2c20 (the
// result unused)

#pragma optimize("t", on)



#include "CParamTextureInfo.h"
void CParamTextureInfo::ReadFromStream(CMemoryStream& stream)   // 0x005b2c40
{
    CMemoryStream* s = &stream;
    CParamClass::ReadFromStream(*s);   // 0x005b25c0 (the base-class member, called directly)
    Size.ReadFromStream(*s);
    CParamTextureInfo::GetStreamSize(); // 0x005b2c20
}
