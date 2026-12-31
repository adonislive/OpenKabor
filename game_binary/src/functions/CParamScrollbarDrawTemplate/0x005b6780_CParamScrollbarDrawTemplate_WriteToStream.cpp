class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"
// 0x005b6780 CParamScrollbarDrawTemplate::WriteToStream (Mac, MMOBUGS EQClasses.h:3383): CParamClass's part (0x005b25f0), UpButton,
// DownButton, Thumb, MiddleTextureInfo (CMemoryStream::PutString 0x005c4b60) and MiddleTint to the stream; then GetStreamSize 0x005b66c0
#pragma optimize("gty", on)

#include "CParamScrollbarDrawTemplate.h"
void CParamScrollbarDrawTemplate::WriteToStream(CMemoryStream& stream)   // 0x005b6780
{
    CMemoryStream* s = &stream;
    CParamClass::WriteToStream(*s);   // 0x005b25f0 (the base-class member, called directly)
    UpButton.WriteToStream(*s);
    DownButton.WriteToStream(*s);
    Thumb.WriteToStream(*s);
    s->PutString(MiddleTextureInfo);   // 0x005c4b60
    MiddleTint.WriteToStream(*s);
    CParamScrollbarDrawTemplate::GetStreamSize(); // 0x005b66c0
}
