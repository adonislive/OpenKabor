class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CParamTextureInfo.h"   // first, before the optimize pragma (its CXStr.h)
// 0x005b2c70 CParamTextureInfo::WriteToStream (Mac, MMOBUGS EQClasses.h:3604): writes the CParamClass part
// (CParamClass::WriteToStream 0x005b25f0) and Size (CParamSize::WriteToStream 0x005b2aa0), then calls GetStreamSize 0x005b2c20 (the
// result unused)

#pragma optimize("t", on)

void CParamTextureInfo::WriteToStream(CMemoryStream& stream)   // 0x005b2c70
{
    CMemoryStream* s = &stream;
    CParamClass::WriteToStream(*s);   // 0x005b25f0 (the base-class member, called directly)
    Size.WriteToStream(*s);
    this->CParamTextureInfo::GetStreamSize();   // 0x005b2c20 (virtual, called directly)
}
