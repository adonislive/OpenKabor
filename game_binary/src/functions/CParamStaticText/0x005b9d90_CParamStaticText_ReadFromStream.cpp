class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
// 0x005b9d90 CParamStaticText::ReadFromStream (Mac, MMOBUGS EQClasses.h:3541): CParamStaticScreenPiece's part (0x005b98e0), then
// NoWrap, AlignCenter, AlignRight from the stream; then GetStreamSize 0x005b9d80

#include "CMemoryStream.h"
static __forceinline bool rdBool_h(CMemoryStream* s) {
    if (*s->Cursor++) return 1;
    return 0;
}


#pragma optimize("t", on)
#include "CParamStaticText.h"
void CParamStaticText::ReadFromStream(CMemoryStream& stream)   // 0x005b9d90
{
    CMemoryStream* buf = &stream;
    CParamStaticScreenPiece::ReadFromStream(*buf);   // 0x005b98e0 (the base-class member, called directly)

    NoWrap = rdBool_h(buf);
    AlignCenter = rdBool_h(buf);
    AlignRight = rdBool_h(buf);
    CParamStaticText::GetStreamSize();   // 0x005b9d80 (called directly)
}
#pragma optimize("", on)
