class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"
// 0x005bedf0 CParamLabel::ReadFromStream (Mac, MMOBUGS EQClasses.h:3256): CParamControl's part (0x005babd0), EQType, NoWrap,
// AlignCenter, AlignRight from the stream; then GetStreamSize 0x005bede0

#pragma optimize("t", on)
static __forceinline bool rdBool_h(CMemoryStream* s) {
    if (*s->Cursor++) return true;
    return false;
}
#pragma optimize("", on)


#pragma optimize("t", on)
#include "CParamLabel.h"
void CParamLabel::ReadFromStream(CMemoryStream& stream)   // 0x005bedf0
{
    CMemoryStream* buf = &stream;
    CParamControl::ReadFromStream(*buf);   // 0x005babd0 (the base-class member, called directly)
    EQType = *(int*)buf->Cursor;
    buf->Cursor += 4;
    NoWrap = rdBool_h(buf);
    AlignCenter = rdBool_h(buf);
    AlignRight = rdBool_h(buf);
    CParamLabel::GetStreamSize();   // 0x005bede0 (qualified = direct)
}
#pragma optimize("", on)
