
// 0x00528b83 CEverQuest::SetOverlaysRedraw
// Mac __ZN10CEverQuest17SetOverlaysRedrawEi, PPC SetOverlaysRedraw__10CEverQuestFi; the old label was CEverQuest__SetOverlaysRedraw.
#include "EQ_Main.h"

#include "CEverQuest.h"
void CEverQuest::SetOverlaysRedraw(int)   // 0x00528b83
{
    EQ_Main* ui = g_pEQMain;
    if (ui) {
        ui->NeedsRedraw = 1;
    }
}
