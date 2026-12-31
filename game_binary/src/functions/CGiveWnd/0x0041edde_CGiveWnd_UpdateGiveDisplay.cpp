#include "CTradeWnd.h"
#include "EQPlayer.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CGiveWnd.h"
#include "CLabel.h"
#include "CButtonWnd.h"
// 0x0041edde CGiveWnd_UpdateGiveDisplay
// Mac (__ZN8CGiveWnd17UpdateGiveDisplayEv), PPC (UpdateGiveDisplay__8CGiveWndFv) and MMOBUGS's list (EQClasses.h:2016); ours:
// UpdateGiveWindowDisplay. It writes the trade target's name (CEverQuest::trimName 0x00537d39) and the four money amounts.
// Callers: Activate 0x0041ec8e, CTradeWnd::UpdateTradeDisplay 0x0043971d.


#include "CXStr.h"

#include "CEverQuest.h"




void CGiveWnd::UpdateGiveDisplay()   // 0x0041edde
{
    char buffer[256];
    EQPlayer* tt = g_pTradeTarget;
    if (tt && NPCName) {
        char* name = g_pEverQuest->trimName(tt->Name); // 0x00537d39
        NPCName->SetWindowTextA(name);
    }
    for (int i = 0; i < 4; i++) {
        if (MyMoney[i]) {
            sprintf(buffer, (char*)"%d",  // 0x005c5f6c; 0x005fb348
                g_pTradeWnd->MyMoneyAmount[i]);
            MyMoney[i]->SetWindowTextA(buffer);
        }
    }
}
