class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CParamGauge.h"
#include "CMemoryStream.h"

// 0x005bce90 CParamGauge::WriteToStream (Mac, MMOBUGS EQClasses.h:3209): writes the CParamControl part
// (CParamControl::WriteToStream 0x005bac70), GaugeDrawTemplate (CParamGaugeDrawTemplate::WriteToStream 0x005b5490), EQType,
// FillTint (CParamRGB::WriteToStream 0x005b2750), DrawLinesFill, LinesFillTint, then the text and gauge offsets; then calls
// GetStreamSize 0x005bcd90 (the result unused)

#pragma optimize("t", on)
void CParamGauge::WriteToStream(CMemoryStream& ms)   // 0x005bce90
{
    CMemoryStream* stream = &ms;
    this->CParamControl::WriteToStream(*stream);   // 0x005bac70 (the base-class member, called directly)
    GaugeDrawTemplate.WriteToStream(*stream);

    *(int*)(stream)->Cursor = EQType;
    stream->Cursor += 4;
    FillTint.WriteToStream(*stream);

    *stream->Cursor = (DrawLinesFill != 0);
    stream->Cursor += 1;
    LinesFillTint.WriteToStream(*stream);

    *(int*)(stream)->Cursor = TextOffsetX;
    stream->Cursor += 4;
    *(int*)(stream)->Cursor = TextOffsetY;
    stream->Cursor += 4;
    *(int*)(stream)->Cursor = GaugeOffsetX;
    stream->Cursor += 4;
    *(int*)(stream)->Cursor = GaugeOffsetY;
    stream->Cursor += 4;

    CParamGauge::GetStreamSize(); // 0x005bcd90
}
#pragma optimize("", on)
