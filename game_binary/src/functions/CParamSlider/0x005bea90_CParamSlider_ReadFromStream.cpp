class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005bea90 CParamSlider::ReadFromStream (Mac, MMOBUGS EQClasses.h:3414): reads the CParamControl part
// (CParamControl::ReadFromStream 0x005babd0), then SliderArt; then calls GetStreamSize 0x005bea80 (the result unused)

#pragma optimize("t", on)
#include "CParamSlider.h"
void CParamSlider::ReadFromStream(CMemoryStream& stream)   // 0x005bea90
{
    CMemoryStream* p = &stream;
    this->CParamControl::ReadFromStream(*p);   // 0x005babd0 (the base-class member, called directly)
    SliderArt = *(int*)(p)->Cursor;
    p->Cursor += 4;
    CParamSlider::GetStreamSize(); // 0x005bea80
}
