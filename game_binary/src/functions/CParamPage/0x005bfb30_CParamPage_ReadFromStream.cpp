class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CXStr.h"
#include "CMemoryStream.h"
#include "CParamPage.h"

// 0x005bfb30 CParamPage::ReadFromStream (Mac, MMOBUGS EQClasses.h:3303): CParamControl's part (0x005babd0), TabText
// (CMemoryStream::GetString 0x005a9330), TabTextColor, TabTextActiveColor (CParamRGB::ReadFromStream 0x005b26f0), TabIcon, TabIconActive,
// Pieces (CMemoryStream::GetUInt32 0x005c4ec0); then GetStreamSize 0x005bfae0
#pragma optimize("t", on)

void CParamPage::ReadFromStream(CMemoryStream& stream)   // 0x005bfb30
{
    CMemoryStream* buf = &stream;
    CParamControl::ReadFromStream(*buf);   // 0x005babd0 (the base-class member, called directly)
    buf->GetString(TabText); // 0x005a9330
    TabTextColor.ReadFromStream(*buf);   // CParamRGB::ReadFromStream 0x005b26f0
    TabTextActiveColor.ReadFromStream(*buf);   // 0x005b26f0
    TabIcon = *(int*)buf->Cursor;
    buf->Cursor += 4;
    TabIconActive = *(int*)buf->Cursor;
    buf->Cursor += 4;
    buf->GetUInt32(Pieces);   // 0x005c4ec0
    CParamPage::GetStreamSize(); // 0x005bfae0
}
#pragma optimize("", on)
