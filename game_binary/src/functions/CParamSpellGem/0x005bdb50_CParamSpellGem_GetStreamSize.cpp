#include "CParamControl.h"

// 0x005bdb50 CParamSpellGem::GetStreamSize (Mac, MMOBUGS EQClasses.h:3443): the CParamControl part's size
// (CParamControl::GetStreamSize 0x005baba0) + SpellGemDrawTemplate's (CParamSpellGemDrawTemplate::GetStreamSize 0x005b5940) + 8 (the
// spell icon offsets)

#include "CParamSpellGem.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CParamSpellGem::GetStreamSize()   // 0x005bdb50
{
    int base = CParamControl::GetStreamSize(); // 0x005baba0
    int subSize = SpellGemDrawTemplate.GetStreamSize();
    return subSize + base + 0x08;
}
