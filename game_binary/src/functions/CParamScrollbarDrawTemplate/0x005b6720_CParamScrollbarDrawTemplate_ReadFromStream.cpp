class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CParamScrollbarDrawTemplate.h"
#include "CMemoryStream.h"
// 0x005b6720 CParamScrollbarDrawTemplate::ReadFromStream (Mac, MMOBUGS EQClasses.h:3382): CParamClass's part (0x005b25c0), UpButton,
// DownButton, Thumb, MiddleTextureInfo (CMemoryStream::GetString 0x005a9330) and MiddleTint from the stream; then GetStreamSize 0x005b66c0

#pragma optimize("t", on)




void CParamScrollbarDrawTemplate::ReadFromStream(CMemoryStream& ms)   // 0x005b6720
{
    CMemoryStream* stream = &ms;
    CParamClass::ReadFromStream(*stream);   // 0x005b25c0 (the base-class member CParamClass::ReadFromStream, called directly)
    UpButton.ReadFromStream(*stream);
    DownButton.ReadFromStream(*stream);
    Thumb.ReadFromStream(*stream);   // CParamFrameTemplate::ReadFromStream 0x005b5c70 (a virtual call)
    stream->GetString(MiddleTextureInfo); // 0x005a9330
    MiddleTint.ReadFromStream(*stream);
    CParamScrollbarDrawTemplate::GetStreamSize(); // 0x005b66c0
}
