// 0x0057ded0 CScreenPieceTemplate::IsType (Mac IsType(unsigned int), MMOBUGS IsType(unsigned int) const; was ours, isTypeInCollection):
// whether RuntimeTypes, the type ids the template's classes added, holds type
// (on the real class -- was the stand-in stub_0057ded0::g_0x0057ded0 with its own copy of RuntimeTypes' fields)
#include "CScreenPieceTemplate.h"

#pragma optimize("t", on)
bool CScreenPieceTemplate::IsType(unsigned int type) const   // 0x0057ded0
{
    int i = 0;
    while (i < RuntimeTypes.Count) {
        if (RuntimeTypes.Pages[i >> RuntimeTypes.PageShift][RuntimeTypes.PageMask & i] == type)
            return 1;
        i++;
    }
    return 0;
}
