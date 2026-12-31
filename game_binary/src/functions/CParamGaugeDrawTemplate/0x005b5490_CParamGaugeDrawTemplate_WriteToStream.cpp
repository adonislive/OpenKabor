class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"
#include "CParamGaugeDrawTemplate.h"   // the real class

// 0x005b5490 CParamGaugeDrawTemplate::WriteToStream (Mac, MMOBUGS EQClasses.h:3225): CParamClass's part (0x005b25f0), then the six
// animation ids to the stream; then GetStreamSize 0x005b5400

#pragma optimize("t", on)
void CParamGaugeDrawTemplate::WriteToStream(CMemoryStream& stream)   // 0x005b5490
{
    CMemoryStream* s = &stream;
    CParamClass::WriteToStream(*s);   // 0x005b25f0 (the base-class member, called directly)

    *(int*)(s)->Cursor = Background;
    s->Cursor += 4;
    *(int*)(s)->Cursor = Fill;
    s->Cursor += 4;
    *(int*)(s)->Cursor = Lines;
    s->Cursor += 4;
    *(int*)(s)->Cursor = LinesFill;
    s->Cursor += 4;
    *(int*)(s)->Cursor = EndCapRight;
    s->Cursor += 4;
    *(int*)(s)->Cursor = EndCapLeft;
    s->Cursor += 4;

    CParamGaugeDrawTemplate::GetStreamSize();   // 0x005b5400 (qualified = direct)
}
