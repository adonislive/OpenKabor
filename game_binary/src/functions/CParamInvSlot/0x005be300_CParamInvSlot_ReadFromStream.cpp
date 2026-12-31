class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005be300 CParamInvSlot::ReadFromStream (Mac, MMOBUGS EQClasses.h:3240): reads the CParamControl part
// (CParamControl::ReadFromStream 0x005babd0), EQType, Background and the item offsets; then calls GetStreamSize 0x005be2f0 (the
// result unused)
#pragma optimize("t", on)



#include "CParamInvSlot.h"
void CParamInvSlot::ReadFromStream(CMemoryStream& stream)   // 0x005be300
{
    CMemoryStream* buf = &stream;
    this->CParamControl::ReadFromStream(*buf);   // 0x005babd0 (the base-class member, called directly)

    EQType = *(int*)(buf)->Cursor;
    buf->Cursor += 4;
    Background = *(int*)(buf)->Cursor;
    buf->Cursor += 4;
    ItemOffsetX = *(int*)(buf)->Cursor;
    buf->Cursor += 4;
    ItemOffsetY = *(int*)(buf)->Cursor;
    buf->Cursor += 4;

    this->CParamInvSlot::GetStreamSize();   // 0x005be2f0 (qualified = direct)
}
#pragma optimize("", on)
