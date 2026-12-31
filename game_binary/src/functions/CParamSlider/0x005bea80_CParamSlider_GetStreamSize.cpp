#include "CParamControl.h"

// 0x005bea80 CParamSlider::GetStreamSize (Mac, MMOBUGS EQClasses.h:3411): the CParamControl part's size
// (CParamControl::GetStreamSize 0x005baba0) + 4 (SliderArt)

#include "CParamSlider.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CParamSlider::GetStreamSize()   // 0x005bea80
{
    return CParamControl::GetStreamSize() + 4; // 0x005baba0
}
