class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"
#include "CParamSlider.h"   // first, before the optimize pragma
// 0x005beac0 CParamSlider::WriteToStream (Mac, MMOBUGS EQClasses.h:3415): writes the CParamControl part
// (CParamControl::WriteToStream 0x005bac70), then SliderArt; then calls GetStreamSize 0x005bea80 (the result unused)

#pragma optimize("t", on)

void CParamSlider::WriteToStream(CMemoryStream& stream)   // 0x005beac0
{
    CMemoryStream* p = &stream;
    this->CParamControl::WriteToStream(*p);   // 0x005bac70 (the base-class member, called directly)
    *(int*)(p)->Cursor = SliderArt;
    p->Cursor += 4;
    this->CParamSlider::GetStreamSize();   // 0x005bea80 (virtual, called directly)
}
#pragma optimize("", on)
