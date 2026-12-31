class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CParamScreenPiece.h"
#include "CMemoryStream.h"
#include "CParamControl.h"
// 0x005bac70 CParamControl::WriteToStream (Mac, MMOBUGS EQClasses.h:3147): CParamScreenPiece's part (0x005b89c0), the four style
// flags, TooltipReference (CMemoryStream::PutString 0x005c4b60), DrawTemplate; then GetStreamSize 0x005baba0
#pragma optimize("t", on)



// 0x005bac70
void CParamControl::WriteToStream(CMemoryStream& stream)   // 0x005bac70
{
    CMemoryStream* buf = &stream;
    CParamScreenPiece::WriteToStream(*buf); // 0x005b89c0
    *buf->Cursor = (Style_VScroll != 0);
    buf->Cursor++;
    *buf->Cursor = (Style_HScroll != 0);
    buf->Cursor++;
    *buf->Cursor = (Style_Transparent != 0);
    buf->Cursor++;
    *buf->Cursor = (Style_Border != 0);
    buf->Cursor++;
    buf->PutString(TooltipReference);
    *(int*)buf->Cursor = DrawTemplate;
    buf->Cursor += 4;
    CParamControl::GetStreamSize(); // 0x005baba0
}
