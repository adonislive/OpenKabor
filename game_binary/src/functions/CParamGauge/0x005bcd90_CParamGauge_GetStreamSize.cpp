#include "CParamControl.h"

// 0x005bcd90 CParamGauge::GetStreamSize (Mac, MMOBUGS EQClasses.h:3205): the CParamControl part's size
// (CParamControl::GetStreamSize 0x005baba0) + GaugeDrawTemplate's (CParamGaugeDrawTemplate::GetStreamSize 0x005b5400) + 4 (EQType)
// + FillTint's and LinesFillTint's (CParamRGB::GetStreamSize 0x005b26e0) + 1 (DrawLinesFill) + 0x10 (the four offsets)




#pragma optimize("t", on)
#include "CParamGauge.h"
int CParamGauge::GetStreamSize()   // 0x005bcd90
{
    int size = CParamControl::GetStreamSize(); // 0x005baba0
    size += GaugeDrawTemplate.GetStreamSize() + 4;
    size += FillTint.GetStreamSize() + 1;
    return size + LinesFillTint.GetStreamSize() + 0x10;
}
#pragma optimize("", on)
