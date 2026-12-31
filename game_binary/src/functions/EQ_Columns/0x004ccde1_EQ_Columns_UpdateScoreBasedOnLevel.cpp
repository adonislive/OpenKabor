
// 0x004ccde1 EQ_Columns_UpdateScoreBasedOnLevel
// Our code's name (Mac and PPC have no symbol for it): it adds (n * n + 1) * 225 points to Current.Score, negated or doubled by
// the active special (0x803, 0x7E2).
#include "EQ_Columns.h"
void EQ_Columns::UpdateScoreBasedOnLevel(int lv)   // 0x004ccde1
{
    int pts=lv*lv*0xE1+0xE1; if(ActiveSpecial==0x803) pts=-pts; else if(ActiveSpecial==0x7E2) pts+=pts; Current.Score+=pts; }
