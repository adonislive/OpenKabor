#include "CRaidWnd.h"
// 0x00430d30 CRaidWnd::ChangeRaidGroupLeader(char* name1, int group, char* name2)
// __thiscall, this=ESI, RET 0xc, __EH_prolog SEH (4 function-scope CXStr dtors)
// Row swap: save row B's 4 cols + color3, copy row A -> B, write saved -> A.
// Twins: 0x00431b10 ResortRaidGroupList (CXStr byval + INTERLOCKED copy ctor),
//        0x0041c8c2 CFriendsWnd_WndNotification (operator= from GetItemText byval).

#include "Interlocked.h"

extern "C" char g_0x0062ffe0;   // empty placeholder string

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

#include "CXStr.h"

#include "CListWnd.h"


void CRaidWnd::ChangeRaidGroupLeader(char* name1, int group, char* name2)   // 0x00430d30
{
    int idx2 = -1;
    CXStr str0, str1, str2, str3;
    int colorSaved;
    int idx1 = FindPlayerIndexInGroup(name1, group); // 0x00431e43
    if (name2)
        idx2 = FindPlayerIndexInGroup(name2, group); // 0x00431e43

    if (idx1 != -1) {
        if (idx2 != -1) {
            str0 = PlayerList->GetItemText(idx2, 1); // 0x00578ed0
            str1 = PlayerList->GetItemText(idx2, 2); // 0x00578ed0
            str2 = PlayerList->GetItemText(idx2, 3); // 0x00578ed0
            str3 = PlayerList->GetItemText(idx2, 4); // 0x00578ed0
            colorSaved = PlayerList->GetItemColor(idx2, 3); // 0x00578fd0
            PlayerList->SetItemText(idx2, 1, PlayerList->GetItemText(idx1, 1)); // 0x00579dc0 ; 0x00578ed0
            PlayerList->SetItemText(idx2, 2, PlayerList->GetItemText(idx1, 2)); // 0x00579dc0 ; 0x00578ed0
            PlayerList->SetItemText(idx2, 3, PlayerList->GetItemText(idx1, 3)); // 0x00579dc0 ; 0x00578ed0
            PlayerList->SetItemText(idx2, 4, PlayerList->GetItemText(idx1, 4)); // 0x00579dc0 ; 0x00578ed0
            PlayerList->SetItemColor(idx2, 3, PlayerList->GetItemColor(idx1, 3)); // 0x00579eb0 ; 0x00578fd0
            PlayerList->SetItemText(idx1, 1, str0); // 0x00579dc0
            PlayerList->SetItemText(idx1, 2, str1); // 0x00579dc0
            PlayerList->SetItemText(idx1, 3, str2); // 0x00579dc0
            PlayerList->SetItemText(idx1, 4, str3); // 0x00579dc0
            PlayerList->SetItemColor(idx1, 3, colorSaved); // 0x00579eb0
        } else {
            int leaderRow = group * 7;
            CXStr label((const char*)&g_0x0062ffe0);
            if (leaderRow != idx1) {
                str0 = PlayerList->GetItemText(leaderRow, 1); // 0x00578ed0
                str1 = PlayerList->GetItemText(leaderRow, 2); // 0x00578ed0
                str2 = PlayerList->GetItemText(leaderRow, 3); // 0x00578ed0
                str3 = PlayerList->GetItemText(leaderRow, 4); // 0x00578ed0
                colorSaved = PlayerList->GetItemColor(leaderRow, 3); // 0x00578fd0
                PlayerList->SetItemText(leaderRow, 1, PlayerList->GetItemText(idx1, 1)); // 0x00579dc0 ; 0x00578ed0
                PlayerList->SetItemText(leaderRow, 2, PlayerList->GetItemText(idx1, 2)); // 0x00579dc0 ; 0x00578ed0
                PlayerList->SetItemText(leaderRow, 3, PlayerList->GetItemText(idx1, 3)); // 0x00579dc0 ; 0x00578ed0
                PlayerList->SetItemText(leaderRow, 4, PlayerList->GetItemText(idx1, 4)); // 0x00579dc0 ; 0x00578ed0
                PlayerList->SetItemColor(leaderRow, 3, PlayerList->GetItemColor(idx1, 3)); // 0x00579eb0 ; 0x00578fd0
                PlayerList->SetItemText(idx1, 1, str0); // 0x00579dc0
                PlayerList->SetItemText(idx1, 2, str1); // 0x00579dc0
                PlayerList->SetItemText(idx1, 3, str2); // 0x00579dc0
                PlayerList->SetItemColor(idx1, 3, colorSaved); // 0x00579eb0
                PlayerList->SetItemText(idx1, 4, str3); // 0x00579dc0
            }
        }
    } else {
        fdebug((const char*)((int)"CRaidWnd::ChangeRaidGroupLeader - new leader not found group# %d, newleader %s"), group, (int)name1);   // 0x00564b10; 0x005fe230
    }
}
