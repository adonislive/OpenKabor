#include "CButtonWnd.h"
#include "CAAWnd.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CStmlWnd.h"
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
// 0x00401789 CAAWnd_UpdateSelected
// __thiscall, this=ESI, /Os base, SEH (local CXStr dtor via __EH_prolog)
// 193 instrs, 27 calls, 10 loops, EDI = zero cache

extern "C" char g_0x0062ffe0[];   // EmptyStringValue


#include "CXStr.h"


#include "StringTable.h"







void CAAWnd::UpdateSelected()   // 0x00401789
{
    int zero = 0;
    CXStr str;
    char buf[1024];

    if (SelectedRow != -1) {
        int sel = Abilities[SelectedTab][SelectedRow][0];
        AltAdvEntry* ability = g_pAltAdvManager->Abilities[(short)sel];
        str = g_0x0062ffe0;

        if (TrainButton) {
            int r = g_pAltAdvManager->CanTrainAbility(g_pCharInfo, sel); // 0x004b812a
            CButtonWnd* w = TrainButton;
            w->IsEnabled = (r != 0);
        }
        if (g_pCharInfo->IsGameMaster) {
            sprintf(buf, "(ID#%d) ", sel);  // 0x005c5f6c; 0x005fb374
            str.operator+=(buf);
        }
        UpdateTimer(); // 0x00401a14

        unsigned int t = ability->ReuseTimer;
        if (t > 0) {
            int hours = t / 0xe10;
            int minutes = t / 0x3c % 0x3c;
            int seconds = t % 0x3c;
            str.operator+=(g_pStringTable->getString(STR_TYPE_ACTIVATED_REFRESH_TIME, (bool*)(zero))); // 0x007f9490; 0x00550efe
            sprintf(buf, " %d:%02d:%02d", hours, minutes, seconds);  // 0x005c5f6c; 0x005fb364
            str.operator+=(buf);
        } else {
            if (HotButton) HotButton->IsEnabled = 0;
            str.operator+=(g_pStringTable->getString(STR_THIS_IS_A_PASSIVE_ABILITY_IT, (bool*)(zero))); // 0x007f9490; 0x00550efe
            if (Timer) {
                Timer->SetWindowTextA(CXStr(g_0x0062ffe0));
            }
        }
        str.operator+=("<BR>");   // 0x005fb35c
        g_pAltAdvManager->GetAbilityReqs(buf, sel); // 0x004b8b78
        str.operator+=(buf);
        str.operator+=("<BR>");   // 0x005fb35c
        int sid = g_pAltAdvManager->Abilities[(short)sel]->DescriptionId;
        str.operator+=(g_pStringTable->getString(sid, 0)); // 0x007f9490; 0x00550efe
        if (Description) {
            Description->SetSTMLText(CXStr(str), 1, (SLinkInfo*)(zero)); // 0x00588e50
        }
    } else {
        if (Description) {
            Description->SetSTMLText(CXStr(g_pStringTable->getString(STR_CLICK_AN_ABILITYS_NAME_FOR_MORE, (bool*)(zero))), 1, (SLinkInfo*)(zero)); // 0x007f9490; 0x00550efe ; 0x00588e50
        }
        if (TrainButton) TrainButton->IsEnabled = 0;
        if (HotButton) HotButton->IsEnabled = 0;
    }
}
