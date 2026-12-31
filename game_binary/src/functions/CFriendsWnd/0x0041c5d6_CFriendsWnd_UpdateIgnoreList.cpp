#include "CFriendsWnd.h"

// 0x0041c5d6 CFriendsWnd_UpdateIgnoreList

#include "CXStr.h"

#include "CListWnd.h"
#include "EQMisc.h"   // g_IgnoreList



void CFriendsWnd::UpdateIgnoreList()   // 0x0041c5d6
{
    if (IgnoreList) {
        IgnoreList->ClearAllSel(); // 0x00579cc0
        IgnoreList->DeleteAll();
        for (int i = 0; i < 30; i++) {
            if (g_IgnoreList[i][0])
                IgnoreList->AddString(g_IgnoreList[i], -1, i, 0); // 0x005797a0
        }
    }
    CXWnd* button = IgnoreDeleteButton;
    if (button)
        button->IsEnabled &= 0;
}
