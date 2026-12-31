class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
// 0x005b3420 CParamFrame::ReadFromStream (Mac, MMOBUGS EQClasses.h:3176): reads the CParamClass part (CParamClass::ReadFromStream 0x005b25c0),
// Texture (CMemoryStream::GetString 0x005a9330), Location, Size, Hotspot and Duration, then Shading and Specular (each a count, the array
// sized to it by ArrayClass2<CParamRGB>::Assure 0x0059d3e0, then each colour), then calls GetStreamSize 0x005b3350 (the result unused)
#include "CMemoryStream.h"

#pragma optimize("t", on)
#include "CParamFrame.h"
void CParamFrame::ReadFromStream(CMemoryStream& stream)   // 0x005b3420
{
    CMemoryStream* s = &stream;
    CParamClass::ReadFromStream(*s);   // 0x005b25c0 (the base-class member, called directly)
    s->GetString(Texture); // 0x005a9330

    Location.ReadFromStream(*s);
    Size.ReadFromStream(*s);
    Hotspot.ReadFromStream(*s);

    Duration = *(int*)(s)->Cursor;
    s->Cursor += 4;

    int primaryCount = *(int*)(s)->Cursor;
    s->Cursor += 4;

    ArrayClass2<CParamRGB>* p = &Shading;
    p->Assure(primaryCount); // 0x0059d3e0
    if (p->Pages)
        p->Count = primaryCount;

    int i = 0;
    if (Shading.Count > 0) {
        do {
            int hi = i >> p->PageShift;
            int lo = p->PageMask & i;
            CParamRGB* item = &p->Pages[hi][lo];
            item->ReadFromStream(*s);
            i++;
        } while (i < Shading.Count);
    }

    int secondaryCount = *(int*)(s)->Cursor;
    s->Cursor += 4;

    p = &Specular;
    p->Assure(secondaryCount); // 0x0059d3e0
    if (p->Pages)
        p->Count = secondaryCount;

    i = 0;
    if (Specular.Count > 0) {
        do {
            int hi = i >> p->PageShift;
            int lo = p->PageMask & i;
            CParamRGB* item = &p->Pages[hi][lo];
            item->ReadFromStream(*s);
            i++;
        } while (i < Specular.Count);
    }

    CParamFrame::GetStreamSize(); // 0x005b3350
}
#pragma optimize("", on)
