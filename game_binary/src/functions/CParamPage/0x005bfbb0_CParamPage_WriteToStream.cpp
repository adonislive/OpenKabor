class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CXStr.h"   // first, before any optimize pragma (CXStr checklist item 15)
#include "CMemoryStream.h"
#include "CParamPage.h"

// 0x005bfbb0 CParamPage::WriteToStream (Mac, MMOBUGS EQClasses.h:3304): CParamControl's part (0x005bac70), TabText
// (CMemoryStream::PutString 0x005c4b60), TabTextColor, TabTextActiveColor (CParamRGB::WriteToStream 0x005b2750), TabIcon, TabIconActive,
// Pieces (CMemoryStream::PutUInt32 0x005c4e60); then GetStreamSize 0x005bfae0


#pragma optimize("t", on)

void CParamPage::WriteToStream(CMemoryStream& stream)   // 0x005bfbb0
{
    CMemoryStream* buf = &stream;
    CParamControl::WriteToStream(*buf);   // 0x005bac70 (the base-class member, called directly)
    buf->PutString(TabText);   // 0x005c4b60
    TabTextColor.WriteToStream(*buf);   // CParamRGB::WriteToStream 0x005b2750
    TabTextActiveColor.WriteToStream(*buf);   // 0x005b2750
    *(int*)buf->Cursor = TabIcon;
    buf->Cursor += 4;
    *(int*)buf->Cursor = TabIconActive;
    buf->Cursor += 4;
    buf->PutUInt32(Pieces);   // 0x005c4e60
    CParamPage::GetStreamSize(); // 0x005bfae0
}
