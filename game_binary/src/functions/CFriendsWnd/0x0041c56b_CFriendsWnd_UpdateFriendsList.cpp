#include "CFriendsWnd.h"

// 0x0041c56b CFriendsWnd_UpdateFriendsList

#include "CXStr.h"

#include "CListWnd.h"
#include "EQMisc.h"   // g_FriendsList



void CFriendsWnd::UpdateFriendsList()   // 0x0041c56b
{
    if (FriendsList) {
        FriendsList->ClearAllSel(); // 0x00579cc0
        FriendsList->DeleteAll();
        for (int i = 0; i < 30; i++) {
            if (g_FriendsList[i][0])
                FriendsList->AddString(g_FriendsList[i], -1, i, 0); // 0x005797a0
        }
    }
    CXWnd* button = DeleteButton;
    if (button)
        button->IsEnabled &= 0;
}
