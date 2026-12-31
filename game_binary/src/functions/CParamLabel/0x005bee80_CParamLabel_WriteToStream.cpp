class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005bee80 CParamLabel::WriteToStream (Mac, MMOBUGS EQClasses.h:3257): CParamControl's part (0x005bac70), EQType, NoWrap,
// AlignCenter, AlignRight to the stream; then GetStreamSize 0x005bede0
#pragma optimize("t", on)



#include "CParamLabel.h"
void CParamLabel::WriteToStream(CMemoryStream& stream)   // 0x005bee80
{
    CMemoryStream* buf = &stream;
    CParamControl::WriteToStream(*buf);   // 0x005bac70 (the base-class member, called directly)

    *(int*)buf->Cursor = EQType;
    buf->Cursor += 4;
    *buf->Cursor = (NoWrap != 0);
    buf->Cursor += 1;
    *buf->Cursor = (AlignCenter != 0);
    buf->Cursor += 1;
    *buf->Cursor = (AlignRight != 0);
    buf->Cursor += 1;

    CParamLabel::GetStreamSize();   // 0x005bede0 (qualified = direct)
}
#pragma optimize("", on)
