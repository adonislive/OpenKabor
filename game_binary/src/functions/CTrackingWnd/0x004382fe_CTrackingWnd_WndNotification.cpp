#include "CDisplay.h"
#include "EQ_Character.h"   // the constants this file now names
#include "CXWnd.h"
#include "CTrackingWnd.h"
#include "EQPlayer.h"
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0
extern int g_0x005fe82c;
extern int g_0x005fe830;
extern int g_0x005fe838;
extern int g_0x007989e4; // best guess: g_trackingUpdateTimer
extern int g_0x007989e8; // best guess: g_trackingTimeout
extern int g_0x007989ec; // best guess: g_lastTrackingUpdateTime
#include "CSidlScreenWnd.h"
// 0x004382fe CTrackingWnd_WndNotification
// __thiscall, ESI=this, RET 0xC (3 stack params)


void __cdecl do_trackfilter(EQPlayer* unused_param, char* filter_command);   // definer's C++ declaration; 0x004f9b3b
void __cdecl do_tracksort(EQPlayer* unused_param, char* sort_command);   // definer's C++ declaration; 0x004f98b1
void __cdecl do_trackplayers(EQPlayer* unused, char* mode_string);   // definer's C++ declaration; 0x004f9764

#include "CListWnd.h"


#include "CEverQuest.h"


#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8





int CTrackingWnd::WndNotification(CXWnd* pSender, unsigned int msg, void* pData)   // 0x004382fe
{
    int sender = (int)pSender;
    int data = (int)pData;
    char buf[512];
    char* filterText;

    if (msg == 1) {
        if (sender == (int)DoneButton) {
            if (g_SkillInUse == SKILL_TRACKING) g_SkillInUse = -1;   // 0x007989e2
            Deactivate();
        }
        if (sender == (int)TrackButton) {
            if (TrackingList != 0) {
                int sel = TrackingList->GetCurSel(); // 0x00578e40
                if (sel >= 0) {
                    int entryIndex = TrackingList->GetItemData(sel); // 0x00578e80
                    if (Entries[entryIndex].Entity != 0) {
                        g_SkillInUse = 0x35;   // 0x007989e2
                        g_pTrackingHiddenTarget = Entries[entryIndex].Entity;
                        g_0x007989e4 = g_pDisplay->GameTimeMs;
                        g_0x007989e8 = g_0x007989e4 + 360000;
                        g_0x007989ec = 0;
                        build_token_string_PARAM((char*)(buf), (int)(STR_YOU_BEGIN_TRACKING), (char*)(g_pEverQuest->trimName(  
                                g_pTrackingHiddenTarget->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
                        g_pEverQuest->dsp_chat(buf, 0x10e, 1); // 0x00537f99
                        Deactivate();
                    }
                }
            }
        } else {
            if (sender == (int)FilterRedButton)      { filterText = "R"; do_trackfilter(0, filterText); }   // 0x004f9b3b; 0x005fe854
            else if (sender == (int)FilterYellowButton) { filterText = "Y"; do_trackfilter(0, filterText); }   // 0x004f9b3b; 0x005fe850
            else if (sender == (int)FilterWhiteButton) { filterText = "W"; do_trackfilter(0, filterText); }   // 0x004f9b3b; 0x005fe84c
            else if (sender == (int)FilterBlueButton) { filterText = "B"; do_trackfilter(0, filterText); }   // 0x004f9b3b; 0x005fe848
            else if (sender == (int)FilterLightBlueButton) { filterText = "L"; do_trackfilter(0, filterText); }   // 0x004f9b3b; 0x005fe844
            else if (sender == (int)FilterGreenButton) { filterText = "G"; do_trackfilter(0, filterText); }   // 0x004f9b3b; 0x005fe840
            else if (sender == (int)TrackSortCombobox) {
                if (data == 0)      { filterText = "N"; do_tracksort(0, filterText); }   // 0x004f98b1; 0x005fe83c
                else if (data == 1) { filterText = (char*)&g_0x005fe838; do_tracksort(0, filterText); }   // 0x004f98b1
                else if (data == 2) { filterText = "C"; do_tracksort(0, filterText); }   // 0x004f98b1; 0x005fe834
                else if (data == 3) { filterText = (char*)&g_0x005fe830; do_tracksort(0, filterText); }   // 0x004f98b1
                else if (data == 4) { filterText = (char*)&g_0x005fe82c; do_tracksort(0, filterText); }   // 0x004f98b1
            }
            else if (sender == (int)TrackPlayersCombobox) {
                char* mode_string;
                if (data == 0) {
                    mode_string = g_pStringTable->getString(STR_OFF, 0); // 0x007f9490; 0x00550efe
                }
                else if (data == 1) {
                    mode_string = g_pStringTable->getString(STR_ON, 0); // 0x007f9490; 0x00550efe
                }
                else if (data == 2) {
                    mode_string = g_pStringTable->getString(STR_GROUP, 0); // 0x007f9490; 0x00550efe
                }
                else goto end;
                do_trackplayers(0, mode_string);   // 0x004f9764
            }
        }
    }
end:
    return CSidlScreenWnd::WndNotification((CXWnd*)(sender), msg, (void*)(data)); // 0x0056e920
}
