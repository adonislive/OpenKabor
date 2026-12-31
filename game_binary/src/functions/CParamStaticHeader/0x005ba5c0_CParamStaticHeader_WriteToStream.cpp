class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CXStr.h"
#include "CMemoryStream.h"

// 0x005ba5c0 CParamStaticHeader::WriteToStream (Mac, MMOBUGS EQClasses.h:3511): CParamStaticScreenPiece's part (0x005b9930),
// FrameTemplate, TextReference (CMemoryStream::PutString 0x005c4b60), TextColor; then GetStreamSize 0x005ba530

#pragma optimize("t", on)
#include "CParamStaticHeader.h"
void CParamStaticHeader::WriteToStream(CMemoryStream& stream)   // 0x005ba5c0
{
    CMemoryStream* w = &stream;
    CParamStaticScreenPiece::WriteToStream(*w); // 0x005b9930 (the base-class member, called directly)
    *(int*)(w)->Cursor = FrameTemplate;
    w->Cursor += 4;
    w->PutString(TextReference);
    TextColor.WriteToStream(*w);
    CParamStaticHeader::GetStreamSize(); // 0x005ba530
}
#pragma optimize("", on)
