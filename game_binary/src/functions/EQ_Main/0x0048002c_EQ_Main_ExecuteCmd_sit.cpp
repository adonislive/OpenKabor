#include "EQPlayer.h"
#include "EQ_PC.h"

// 0x0048002c EQ_Main_ExecuteCmd_sit
// Our code's name; Mac and PPC have no EQ_Main name for it.
// member function of EQ_Main, ECX=this (callers: ExecuteCmd 0x0054050c, do_book 0x004fcfa6, doHotButton 0x00495861, doCharIconAnim 0x0047f6ee), no params

#include "EQ_Character.h"

#include "StringTable.h"

#include "CEverQuest.h"
#include "EQ_Main.h"

#pragma optimize("", on)

#include "EQMisc.h"   // _EverQuestinfo, g_EverQuestinfo
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
void EQ_Main::ExecuteCmd_sit()   // 0x0048002c
{
    if ((char)g_pSelf->StandingState == 0x69) return;

    if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
        g_EverQuestinfo.SetAutoAttack(0);
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_AUTO_ATTACK_IS_OFF, 0), 0xd, 1); // 0x007f9490; 0x00550efe
    }

    char state = (char)g_pSelf->StandingState;
    if (state != 0x6e && state != 0x66) {
        g_pEverQuest->Sit(); // 0x00530bd1
    }

    Deactivate();   // vtable slot 2

    LastActionCode |= (short)0xffff;
    PressedAction |= (short)0xffff;
    ReleasedAction |= (short)0xffff;

    ReturnScreen = CurrentScreen;
    CurrentScreen = 5;

    short hasSkill = g_pCharInfo->HasSkill(SKILL_MEDITATE); // 0x004b9f08
    if (hasSkill != 0) {
        Meditating = 1;
    }
    NeedsRedraw = 1;

    Activate();   // vtable slot 1
}
