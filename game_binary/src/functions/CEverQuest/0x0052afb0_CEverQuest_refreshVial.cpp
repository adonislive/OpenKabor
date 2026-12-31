
// 0x0052afb0 CEverQuest::refreshVial
// Mac __ZN10CEverQuest11refreshVialEv, PPC refreshVial__10CEverQuestFv; the old label was CEverQuest__refreshVial.
#include "EQ_Main.h"

#include "CEverQuest.h"
void CEverQuest::refreshVial()   // 0x0052afb0
{
    EQ_Main* ui = g_pEQMain;
    if (ui) {
        ui->DrawnHpBar |= (short)0xffff;
        ui = g_pEQMain;
        ui->NeedsRedraw = 1;
    }
}
