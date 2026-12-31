#include <time.h>  // ctime (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CButtonWnd.h"
#include "CPetitionQWnd.h"
#include "CEditWnd.h"
// 0x0042e2e8 CPetitionQWnd_FillFields - attempt 2
// Mac (__ZN13CPetitionQWnd10FillFieldsEv), PPC (FillFields__13CPetitionQWndFv) and MMOBUGS's list (EQClasses.h:3685,
// EQClasses.cpp:2417); ours: ShowPetition. It fills the window's child windows from Petition.
// Callers: ClearCurrentPetition 0x0042e2a0, CheckedOut 0x0042e20c.
// __thiscall, this=ESI, /Os base, SEH (local CXStr dtor via __EH_prolog)
// 700B, 203 instrs, 42 calls, 2 loops, 10 branches
// FIX: Convert CEverQuest::GetClassDesc/RaceDesc2 and EQWorldData::GetZoneNameFromIndex
//      to __thiscall member functions instead of cdecl

extern "C" int g_0x0062ffe0;  // empty string ""


#include "CXStr.h"

#include "CStmlWnd.h"
#include "EQWorldData.h"

#include "CEverQuest.h"

void __cdecl ConvertItemTags(CXStr& str, char flag);   // definer's C++ declaration; 0x00502322

void CPetitionQWnd::FillFields()   // 0x0042e2e8
{
    char zoneBuf[0x400];
    CXStr local(Petition.user_text);
    ConvertItemTags(local, 1);   // 0x00502322
    UserText->SetSTMLText(local, 1, 0); // 0x00588e50
    GMText->SetSTMLText(CXStr(Petition.GmText), 1, 0); // 0x00588e50
    LogBugButton->SetCheck(0); // 0x00595790
    LogFeedbackButton->SetCheck(0); // 0x00595790
    LogGuideButton->SetCheck(0); // 0x00595790
    char ok = g_pEQWorldData->GetZoneNameFromIndex(Petition.zoneid, zoneBuf); // 0x00523f73
    Zone->SetWindowTextA(CXStr("Unknown"));   // 0x005fcbf8
    if (ok) {
        Zone->SetWindowTextA(CXStr(zoneBuf));
    }
    char* fmt = (char*)"%d";   // 0x005fb348
    sprintf(zoneBuf, fmt, Petition.level);  // 0x005c5f6c
    Level->SetWindowTextA(CXStr(zoneBuf));
    Class->SetWindowTextA(CXStr(g_pEverQuest->GetClassDesc((short)Petition.cclass))); // 0x0052d5f1
    Race->SetWindowTextA(CXStr(g_pEverQuest->GetRaceDesc((short)Petition.race))); // 0x0052db3a
    Character->SetWindowTextA(CXStr(Petition.char_name));
    sprintf(zoneBuf, fmt, Petition.num_checkouts);  // 0x005c5f6c
    CheckOuts->SetWindowTextA(CXStr(zoneBuf));
    UserHandle->SetWindowTextA(CXStr(Petition.user_handle));
    LastGuide->SetWindowTextA(CXStr(Petition.guide_handle));
    int t = Petition.time_in;
    Time->SetWindowTextA(CXStr(ctime((const time_t *)(&t))));  // 0x005c788d
    GMInput->SetWindowTextA(CXStr((const char*)&g_0x0062ffe0));
    sprintf(zoneBuf, fmt, Petition.unavailable);  // 0x005c5f6c
    UnavailableCount->SetWindowTextA(CXStr(zoneBuf));
}
