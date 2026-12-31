#include "EQ_Book.h"

// 0x00528b1e CEverQuest::SetAutoFlags
// Mac __ZN10CEverQuest12SetAutoFlagsEv, PPC SetAutoFlags__10CEverQuestFv (in this function's slot). Ours was EnableBookWindowUI;
// the book is only its guard: it sets EQ_Main's flags.
#include "EQ_Main.h"

#include "CEverQuest.h"
void CEverQuest::SetAutoFlags()   // 0x00528b1e
{
    EQ_Main* ui = g_pEQMain;
    if (ui != 0) {
        if (g_pBook->Active == 0) {
            g_pEQMain->DetailedInventoryOpen = 1;
            g_pEQMain->Unknown98B64[0] = 1;
            g_pEQMain->Unknown98B64[2] = 1;
            g_pEQMain->Unknown98B64[3] = 1;
            g_pEQMain->Unknown98B64[1] = 1;
            g_pEQMain->Deactivate();   // vtable slot 2
            g_pEQMain->Activate();   // vtable slot 1
        }
    }
}
