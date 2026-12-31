class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b9e10 CParamStaticText::WriteToStream (Mac, MMOBUGS EQClasses.h:3542): CParamStaticScreenPiece's part (0x005b9930), then
// NoWrap, AlignCenter, AlignRight to the stream; then GetStreamSize 0x005b9d80



#pragma optimize("t", on)
#include "CParamStaticText.h"
void CParamStaticText::WriteToStream(CMemoryStream& stream)   // 0x005b9e10
{
    CMemoryStream* buf = &stream;
    CParamStaticScreenPiece::WriteToStream(*buf); // 0x005b9930 (the base-class member, called directly)

    *(char*)(buf)->Cursor = (NoWrap != 0);
    buf->Cursor += 1;
    *(char*)(buf)->Cursor = (AlignCenter != 0);
    buf->Cursor += 1;
    *(char*)(buf)->Cursor = (AlignRight != 0);
    buf->Cursor += 1;

    CParamStaticText::GetStreamSize();   // 0x005b9d80 (called directly)
}
#pragma optimize("", on)
