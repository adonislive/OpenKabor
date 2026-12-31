class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
// 0x005c0b80 CParamScreen::WriteToStream (Mac, MMOBUGS EQClasses.h:3351): CParamControl's part (0x005bac70), the four style flags,
// Pieces (CMemoryStream::PutUInt32 0x005c4e60); then GetStreamSize 0x005c0ac0
#pragma optimize("t", on)

#include "CParamScreen.h"
#include "CMemoryStream.h"
void CParamScreen::WriteToStream(CMemoryStream& stream)   // 0x005c0b80
{
    CMemoryStream* buf = &stream;
    CParamControl::WriteToStream(*buf);   // 0x005bac70 (the base-class member, called directly)
    *buf->Cursor = (Style_Titlebar != 0);
    buf->Cursor++;
    *buf->Cursor = (Style_Closebox != 0);
    buf->Cursor++;
    *buf->Cursor = (Style_Minimizebox != 0);
    buf->Cursor++;
    *buf->Cursor = (Style_Sizable != 0);
    buf->Cursor++;
    buf->PutUInt32(Pieces);   // 0x005c4e60
    CParamScreen::GetStreamSize(); // 0x005c0ac0
}
#pragma optimize("", on)
