#include "CParamControl.h"

// 0x005be780 CParamEditbox::GetStreamSize (Mac, MMOBUGS EQClasses.h:3159): the CParamControl part's size
// (CParamControl::GetStreamSize 0x005baba0) + 1 (Style_Multiline)

#include "CParamEditbox.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CParamEditbox::GetStreamSize()   // 0x005be780
{
    return CParamControl::GetStreamSize() + 1; // 0x005baba0
}
