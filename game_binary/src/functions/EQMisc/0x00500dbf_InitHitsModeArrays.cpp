// 0x00500dbf InitHitsModeArrays
// Mac __Z18InitHitsModeArraysv, PPC InitHitsModeArrays__Fv (PPC's do_clearhits calls it). The old label was do_clearhits,
// which is 0x00500dba, the 5-byte jump here.

#include "EQMisc.h"   // ahit

void __cdecl InitHitsModeArrays()   // 0x00500dbf
{
    int i;

    for (i = 0; i < 15; i++) {
        s_aMyHits[i].Damage = -42;
        s_aMyHits[i].Time = 0;
        s_aMyHits[i].Message[0] = 0;
        s_aMyHits[i].AttackType[0] = 0;
        s_aMyHits[i].Source[0] = 0;
        s_aMyHits[i].Target[0] = 0;
    }
    s_iCurrMyHit = 0;

    for (i = 0; i < 15; i++) {
        s_aOtherHitsMe[i].Damage = -42;
        s_aOtherHitsMe[i].Time = 0;
        s_aOtherHitsMe[i].Message[0] = 0;
        s_aOtherHitsMe[i].AttackType[0] = 0;
        s_aOtherHitsMe[i].Source[0] = 0;
        s_aOtherHitsMe[i].Target[0] = 0;
    }
    s_iCurrOtherHitsMe = 0;

    for (i = 0; i < 15; i++) {
        s_aOtherHitsOther[i].Damage = -42;
        s_aOtherHitsOther[i].Time = 0;
        s_aOtherHitsOther[i].Message[0] = 0;
        s_aOtherHitsOther[i].AttackType[0] = 0;
        s_aOtherHitsOther[i].Source[0] = 0;
        s_aOtherHitsOther[i].Target[0] = 0;
    }
    s_iCurrOtherHitsOther = 0;
}
