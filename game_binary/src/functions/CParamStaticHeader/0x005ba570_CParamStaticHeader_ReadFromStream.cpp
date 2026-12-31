class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CXStr.h"
#include "CMemoryStream.h"

// 0x005ba570 CParamStaticHeader::ReadFromStream (Mac, MMOBUGS EQClasses.h:3510): CParamStaticScreenPiece's part (0x005b98e0),
// FrameTemplate, TextReference (CMemoryStream::GetString 0x005a9330), TextColor; then GetStreamSize 0x005ba530

#pragma optimize("t", on)
#include "CParamStaticHeader.h"
void CParamStaticHeader::ReadFromStream(CMemoryStream& stream)   // 0x005ba570
{
    CMemoryStream* p = &stream;
    CParamStaticScreenPiece::ReadFromStream(*p);   // 0x005b98e0 (the base-class member, called directly)
    FrameTemplate = *(int*)(p)->Cursor;
    p->Cursor += 4;
    p->GetString(TextReference); // 0x005a9330
    TextColor.ReadFromStream(*p);
    CParamStaticHeader::GetStreamSize(); // 0x005ba530
}
#pragma optimize("", on)
