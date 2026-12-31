class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"
#include "CParamGaugeDrawTemplate.h"   // the real class

// 0x005b5410 CParamGaugeDrawTemplate::ReadFromStream (Mac, MMOBUGS EQClasses.h:3224): CParamClass's part (0x005b25c0), then the six
// animation ids from the stream; then GetStreamSize 0x005b5400

#pragma optimize("t", on)
void CParamGaugeDrawTemplate::ReadFromStream(CMemoryStream& stream)   // 0x005b5410
{
    CMemoryStream* src = &stream;
    CParamClass::ReadFromStream(*src);   // 0x005b25c0 (the base-class member, called directly)
    Background = *(int*)(src)->Cursor;
    src->Cursor += 4;
    Fill = *(int*)(src)->Cursor;
    src->Cursor += 4;
    Lines = *(int*)(src)->Cursor;
    src->Cursor += 4;
    LinesFill = *(int*)(src)->Cursor;
    src->Cursor += 4;
    EndCapRight = *(int*)(src)->Cursor;
    src->Cursor += 4;
    EndCapLeft = *(int*)(src)->Cursor;
    src->Cursor += 4;
    CParamGaugeDrawTemplate::GetStreamSize();   // 0x005b5400 (qualified = direct)
}
#pragma optimize("", on)
