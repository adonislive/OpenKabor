#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CGiveWnd.h"
#include "CTradeWnd.h"
#include "CButtonWnd.h"
#include "CLabel.h"
// 0x0043971d CTradeWnd_UpdateTradeDisplay
// __thiscall, this=ESI, EBP frame, void return
// SetWindowText vtable[0xec] takes CXStr by value (CAAWnd_UpdateTimer pattern)

#include "CEverQuest.h"

extern "C" int sprintf(char*, const char*, ...);

#include "CXStr.h"






void CTradeWnd::UpdateTradeDisplay()   // 0x0043971d
{
    char buf[256];

    CGiveWnd* gw = g_pGiveWnd;
    if (gw->Activated) {
        gw->UpdateGiveDisplay(); // 0x0041edde
        return;
    }

    int green = (int)0xff00ff00;
    int red = (int)0xffff0000;

    if (g_pTradeTarget != 0) {
        if (HisName != 0) {
            if (AcceptState) HisName->TextColor = green; else HisName->TextColor = red;
            HisName->SetWindowTextA(g_pEverQuest->trimName(g_pTradeTarget->Name)); // 0x00537d39
        }
    }

    if (g_pCharInfo != 0) {
        if (MyName != 0) {
            if (DisplayState) MyName->TextColor = green; else MyName->TextColor = red;
            MyName->SetWindowTextA(g_pEverQuest->trimName(g_pCharInfo->Name)); // 0x00537d39
        }
    }

    for (int i = 0; i < 4; i++) {
        if (HisMoney[i]) {
            sprintf(buf, "%d", HisMoneyAmount[i]);   // 0x005fb348
            HisMoney[i]->SetWindowTextA(buf);
        }
        if (MyMoney[i]) {
            sprintf(buf, "%d", MyMoneyAmount[i]);   // 0x005fb348
            MyMoney[i]->SetWindowTextA(buf);
        }
    }
}
