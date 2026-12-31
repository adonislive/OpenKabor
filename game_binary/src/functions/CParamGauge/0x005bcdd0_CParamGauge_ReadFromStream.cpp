class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"
// 0x005bcdd0 CParamGauge::ReadFromStream (Mac, MMOBUGS EQClasses.h:3208): reads the CParamControl part
// (CParamControl::ReadFromStream 0x005babd0), GaugeDrawTemplate (CParamGaugeDrawTemplate::ReadFromStream 0x005b5410), EQType,
// FillTint (CParamRGB::ReadFromStream 0x005b26f0), DrawLinesFill, LinesFillTint, then the text and gauge offsets; then calls
// GetStreamSize 0x005bcd90 (the result unused)

#pragma optimize("t", on)




static __forceinline bool rdBool_h(CMemoryStream* s) {
    if (*s->Cursor++) return 1;
    return 0;
}


#include "CParamGauge.h"
void CParamGauge::ReadFromStream(CMemoryStream& stream)   // 0x005bcdd0
{
    CMemoryStream* buf = &stream;
    this->CParamControl::ReadFromStream(*buf);   // 0x005babd0 (the base-class member, called directly)
    GaugeDrawTemplate.ReadFromStream(*buf);

    EQType = *(int*)(buf)->Cursor;
    buf->Cursor += 4;
    FillTint.ReadFromStream(*buf);

    DrawLinesFill = rdBool_h(buf);
    LinesFillTint.ReadFromStream(*buf);

    TextOffsetX = *(int*)(buf)->Cursor;
    buf->Cursor += 4;
    TextOffsetY = *(int*)(buf)->Cursor;
    buf->Cursor += 4;
    GaugeOffsetX = *(int*)(buf)->Cursor;
    buf->Cursor += 4;
    GaugeOffsetY = *(int*)(buf)->Cursor;
    buf->Cursor += 4;

    CParamGauge::GetStreamSize(); // 0x005bcd90
}

#pragma optimize("", on)
