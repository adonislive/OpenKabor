#include "CParamClass.h"

// 0x005b8080 CParamSliderDrawTemplate::GetStreamSize (Mac, MMOBUGS EQClasses.h:3427): CParamClass's size (0x005b25a0) + Thumb's + 12
// (the three animation ids)

#include "CParamSliderDrawTemplate.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CParamSliderDrawTemplate::GetStreamSize()   // 0x005b8080
{
    int base = CParamClass::GetStreamSize(); // 0x005b25a0
    int subSize = Thumb.GetStreamSize();
    return subSize + base + 0x0c;
}
