class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CXStr.h"   // first, before any optimize pragma
#include "CMemoryStream.h"

// 0x005b3530 CParamFrame::WriteToStream (Mac, MMOBUGS EQClasses.h:3177): writes the CParamClass part (CParamClass::WriteToStream 0x005b25f0),
// Texture (CMemoryStream::PutString 0x005c4b60), Location, Size, Hotspot and Duration, then Shading and Specular (each its count, then
// each colour), then calls GetStreamSize 0x005b3350 (the result unused). Source shape: `int i` declared at the top, set to 0 between the
// member writes and Duration

#pragma optimize("t", on)
#include "CParamFrame.h"
void CParamFrame::WriteToStream(CMemoryStream& stream)   // 0x005b3530
{
    CMemoryStream* buf = &stream;
    int i;

    CParamClass::WriteToStream(*buf);   // 0x005b25f0 (the base-class member, called directly)
    buf->PutString(Texture);   // 0x005c4b60
    Location.WriteToStream(*buf);
    Size.WriteToStream(*buf);
    Hotspot.WriteToStream(*buf);

    i = 0;

    *(int*)(buf)->Cursor = Duration;
    buf->Cursor += 4;

    *(int*)(buf)->Cursor = Shading.Count;
    buf->Cursor += 4;

    if (Shading.Count > 0) {
        do {
            int idx = Shading.PageMask & i;
            CParamRGB* e = &Shading.Pages[i >> Shading.PageShift][idx];
            e->WriteToStream(*buf);
            i++;
        } while (i < Shading.Count);
    }

    *(int*)(buf)->Cursor = Specular.Count;
    buf->Cursor += 4;

    i = 0;
    if (Specular.Count > 0) {
        do {
            int idx = Specular.PageMask & i;
            CParamRGB* e = &Specular.Pages[i >> Specular.PageShift][idx];
            e->WriteToStream(*buf);
            i++;
        } while (i < Specular.Count);
    }

    CParamFrame::GetStreamSize(); // 0x005b3350
}
#pragma optimize("", on)
