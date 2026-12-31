class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005be370 CParamInvSlot::WriteToStream (Mac, MMOBUGS EQClasses.h:3241): writes the CParamControl part
// (CParamControl::WriteToStream 0x005bac70), EQType, Background and the item offsets; then calls GetStreamSize 0x005be2f0 (the
// result unused)
#pragma optimize("t", on)



#include "CParamInvSlot.h"
void CParamInvSlot::WriteToStream(CMemoryStream& stream)   // 0x005be370
{
    CMemoryStream* buf = &stream;
    this->CParamControl::WriteToStream(*buf);   // 0x005bac70 (the base-class member, called directly)

    *(int*)(buf)->Cursor = EQType;
    buf->Cursor += 4;
    *(int*)(buf)->Cursor = Background;
    buf->Cursor += 4;
    *(int*)(buf)->Cursor = ItemOffsetX;
    buf->Cursor += 4;
    *(int*)(buf)->Cursor = ItemOffsetY;
    buf->Cursor += 4;

    this->CParamInvSlot::GetStreamSize();   // 0x005be2f0 (qualified = direct)
}
#pragma optimize("", on)
