#include "CParamClass.h"
#include "CMemoryStream.h"
#include "ArrayClass2.h"
// 0x005b3350 CParamFrame::GetStreamSize (Mac, MMOBUGS EQClasses.h:3174): CParamClass's stream size (CParamClass::GetStreamSize 0x005b25a0)
// plus Texture's (CMemoryStream::GetStringSize 0x005c4b40), Location's, Size's and Hotspot's, 8 (Duration and Shading's count), each
// Shading colour's, 4 (Specular's count) and each Specular colour's

#pragma optimize("t", on)

#include "CParamFrame.h"
int CParamFrame::GetStreamSize()   // 0x005b3350
{
    int total = CParamClass::GetStreamSize(); // 0x005b25a0
    total += CMemoryStream::GetStringSize(Texture);   // 0x005c4b40
    total += Location.GetStreamSize();
    total += Size.GetStreamSize();
    total += Hotspot.GetStreamSize();
    total += 8;
    int i = 0;
    if (Shading.Count > 0) {
        do {
            CParamRGB* e = &Shading.Pages[i >> Shading.PageShift][i & Shading.PageMask];
            total += e->GetStreamSize();
            i++;
        } while (i < Shading.Count);
    }
    total += 4;
    i = 0;
    if (Specular.Count > 0) {
        do {
            CParamRGB* e = &Specular.Pages[i >> Specular.PageShift][i & Specular.PageMask];
            total += e->GetStreamSize();
            i++;
        } while (i < Specular.Count);
    }
    return total;
}
