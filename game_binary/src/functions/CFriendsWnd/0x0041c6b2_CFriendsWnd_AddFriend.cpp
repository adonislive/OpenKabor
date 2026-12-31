#include "EQPlayer.h"
#include "CFriendsWnd.h"
#include "CEditWnd.h"
// 0x0041c6b2 CFriendsWnd_AddFriend
// Adapted from proven twin 0x0041c7ba CFriendsWnd_AddIgnore (byte-identical structure)
// Deltas: list 0x160->0x14c, editWnd 0x15c->0x148, /ignore 0x004fc7d6->/friends 0x004f5a37,
//         UpdateIgnoreList 0x0041c5d6->UpdateFriendsList 0x0041c56b

#include "CXWnd.h"
#include "CListWnd.h"

#include "CXStr.h"
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0

void __cdecl do_friends(EQPlayer* unused, char* friendName);   // definer's C++ declaration; 0x004f5a37







inline int TextLen_af(const CXStr& s) { return s.rep ? *(int*)(s.rep + 8) : 0; }   // the string's length (+8 in its rep), read inline
void CFriendsWnd::AddFriend()   // 0x0041c6b2
{
    if (FriendsList && NameInput) {
        FriendsList->SetCurSel(-1); // 0x00579af0
        CXStr str1 = NameInput->GetWindowTextA();
        int len = str1.rep ? *(int*)(str1.rep + 8) : 0;
        if (len > 0) {
            char* name = str1.operator char*(); // 0x00577e80
            do_friends(g_pSelf, name);   // 0x004f5a37
            NameInput->SetWindowTextA(g_0x0062ffe0);   // 0x0062ffe0
        }
        UpdateFriendsList(); // 0x0041c56b
        FriendsList->SetFocus(); // 0x00572290
        if ((int)AddButton) {
            CXWnd* w;
            (w = AddButton)->IsEnabled = (TextLen_af(NameInput->GetWindowTextA()) != 0);   // the result is freed after the store
        }
    }
}
