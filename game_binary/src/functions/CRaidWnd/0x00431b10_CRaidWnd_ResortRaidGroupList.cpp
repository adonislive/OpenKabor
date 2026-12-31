#include "CRaidWnd.h"
// 0x00431b10 CRaidWnd::ResortRaidGroupList(int, int)
// Pattern: __EH_prolog SEH + shift-up loop with GetItemText/SetItemText/GetItemColor/SetItemColor
//          for cols 1, 2, 3, 4 (col 1 + 3 have color shift; col 2 + 4 just text shift)
//          Then clear row 'from' with empty CXStr + gray color + 3 by-value text copies.

#include "Interlocked.h"

extern "C" int g_0x0062ffe0;   // empty placeholder string

#include "CXStr.h"

#include "CListWnd.h"


void CRaidWnd::ResortRaidGroupList(int startRow, int groupNum)   // 0x00431b10
{
    CXStr text((const char*)&g_0x0062ffe0);
    int end = groupNum * 7 + 5;
    for (int i = startRow; i < end; i++) {
        int from = i + 1;
        PlayerList->SetItemText(i, 1, PlayerList->GetItemText(from, 1)); // 0x00579dc0 ; 0x00578ed0
        PlayerList->SetItemColor(i, 1, PlayerList->GetItemColor(from, 1)); // 0x00579eb0 ; 0x00578fd0
        PlayerList->SetItemText(i, 2, PlayerList->GetItemText(from, 2)); // 0x00579dc0 ; 0x00578ed0
        PlayerList->SetItemText(i, 3, PlayerList->GetItemText(from, 3)); // 0x00579dc0 ; 0x00578ed0
        PlayerList->SetItemColor(i, 3, PlayerList->GetItemColor(from, 3)); // 0x00579eb0 ; 0x00578fd0
        PlayerList->SetItemText(i, 4, PlayerList->GetItemText(from, 4)); // 0x00579dc0 ; 0x00578ed0

        PlayerList->SetItemText(from, 1, CXStr((const char*)"empty")); // 0x00579dc0; 0x005fe1e4
        PlayerList->SetItemColor(from, 1, 0xFF808080); // 0x00579eb0
        PlayerList->SetItemText(from, 2, text); // 0x00579dc0
        PlayerList->SetItemText(from, 3, text); // 0x00579dc0
        PlayerList->SetItemText(from, 4, text); // 0x00579dc0
    }
}
