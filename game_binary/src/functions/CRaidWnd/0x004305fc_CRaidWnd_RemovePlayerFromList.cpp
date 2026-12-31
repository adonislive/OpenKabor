#include "CRaidWnd.h"

// 0x004305fc CRaidWnd_RemovePlayerFromList
// Pattern: __EH_prolog SEH + CXStr ctor + CXStr by-value to SetItemText/SetItemColor
// Twin: 0x00430982 CRaidWnd_SetRaidMemberRank
//
// Structure:
//   CXWnd::OnProcessFrame() at start (actually it's __EH_prolog SEH preamble - cookie 0x5d9828)
//   if (isActive) {
//     CXStr text(emptyStrGlobal);  // constructed always, dtor at end
//     if (groupIndex == -1) {
//       int row = FindIndexNotInGroupList(name);
//       if (row != -1) listUngrouped->RemoveString(row);
//     } else {
//       int idx = FindPlayerIndexInGroup(name, groupIndex);
//       if (idx != -1) {
//         listGroup->SetItemText(idx, 1, CXStr(rankPlaceholder));  // temp ctor
//         listGroup->SetItemColor(idx, 1, 0xFF808080);
//         listGroup->SetItemText(idx, 2, text);  // copy ctor (LOCK INC)
//         listGroup->SetItemText(idx, 3, text);  // copy ctor
//         listGroup->SetItemText(idx, 4, text);  // copy ctor
//         ResortRaidGroupList(idx, groupIndex);
//       }
//     }
//   }

#include "Interlocked.h"

extern "C" int g_0x0062ffe0;

#include "CXStr.h"

#include "CListWnd.h"


void CRaidWnd::RemovePlayerFromList(char* playerName, int groupIndex)   // 0x004305fc
{
    if ((int)SidlPiece) {
        CXStr text((const char*)&g_0x0062ffe0);
        if (groupIndex == -1) {
            int row = FindIndexNotInGroupList(playerName); // 0x00431d89
            if (row != -1) {
                NotInGroupPlayerList->RemoveString(row); // 0x00579970
            }
        } else {
            int idx = FindPlayerIndexInGroup(playerName, groupIndex); // 0x00431e43
            if (idx != -1) {
                PlayerList->SetItemText(idx, 1, CXStr((const char*)"empty")); // 0x00579dc0; 0x005fe1e4
                PlayerList->SetItemColor(idx, 1, 0xFF808080); // 0x00579eb0
                PlayerList->SetItemText(idx, 2, text); // 0x00579dc0
                PlayerList->SetItemText(idx, 3, text); // 0x00579dc0
                PlayerList->SetItemText(idx, 4, text); // 0x00579dc0
                ResortRaidGroupList(idx, groupIndex); // 0x00431b10
            }
        }
    }
}
