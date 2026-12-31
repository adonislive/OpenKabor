#include "CChatWindow.h"
#include "EQPlayer.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "CSidlScreenWnd.h"
#include "CFriendsWnd.h"
#include "CEditWnd.h"
#include "CChatManager.h"
// 0x0041c8c2 CFriendsWnd_WndNotification
// __thiscall, this=ESI, RET 0xC, __EH_prolog SEH (CXStr local dtors)

class CEverQuest;
extern "C" char g_0x0079856c;   // InChatMode

void __cdecl do_friends(EQPlayer* unused, char* friendName);   // definer's C++ declaration; 0x004f5a37
void __cdecl do_ignore(EQPlayer* pc, char* playerName);   // definer's C++ declaration; 0x004fc7d6

#include "CXStr.h"
#include "CListWnd.h"


#include "StringTable.h"


static inline int cxLen(const CXStr& s) { return s.rep ? *(int*)(s.rep + 8) : 0; }


#include "CXWnd.h"
#define VF virtual void

#undef VF




#include "CEverQuest.h"



int CFriendsWnd::WndNotification(CXWnd* pWnd, unsigned int msg, void* data)   // 0x0041c8c2
{
    int friendSel = -1;
    CXStr friendName;
    if (FriendsList) {
        friendSel = FriendsList->GetCurSel();
        if (friendSel != -1)
            friendName = FriendsList->GetItemText(friendSel, 0);   // CXStr::operator=(const CXStr&) 0x00576140
    }
    int ignoreSel = -1;
    CXStr ignoreName;
    if (IgnoreList) {
        ignoreSel = IgnoreList->GetCurSel();
        if (ignoreSel != -1)
            ignoreName = IgnoreList->GetItemText(ignoreSel, 0);   // CXStr::operator=(const CXStr&) 0x00576140
    }

    if ((*(unsigned int*)&msg) == 0xd) {
        if (((void*)pWnd) == (void*)NameInput) {
            if (AddButton) {
                int len; CXWnd* w;
                len = cxLen(NameInput->GetWindowTextA()), w = AddButton, w->IsEnabled = (char)(len != 0);
            }
            return 0;
        }
        if (((void*)pWnd) == (void*)IgnoreNameInput) {
            if (IgnoreAddButton) {
                int len; CXWnd* w;
                len = cxLen(IgnoreNameInput->GetWindowTextA()), w = IgnoreAddButton, w->IsEnabled = (char)(len != 0);
            }
            return 0;
        }
    } else if ((*(unsigned int*)&msg) == 6) {
        if (((void*)pWnd) == (void*)NameInput) { AddFriend(); return 1; } // 0x0041c6b2
        if (((void*)pWnd) == (void*)IgnoreNameInput) { AddIgnore(); return 1; } // 0x0041c7ba
    } else if ((*(unsigned int*)&msg) == 1) {
        if (((void*)pWnd) == (void*)Subwindows) {
            UpdateFriendsList(); // 0x0041c56b
            UpdateIgnoreList(); // 0x0041c5d6
        } else if (((void*)pWnd) == (void*)WhoButton) {
            char buf1[256];
            if (friendSel == -1) {
                char* def = g_pStringTable->getString(STR_ALL, 0); // 0x007f9490; 0x00550efe
                sprintf(buf1, "%s %s", g_pStringTable->getString(STR_FRIEND, 0), def);  // 0x007f9490; 0x005c5f6c; 0x00550efe; 0x005fc4c4
            } else {
                char* def = g_pStringTable->getString(STR_ALL, 0); // 0x007f9490; 0x00550efe
                sprintf(buf1, "%s %s", friendName.operator char*(), def);  // 0x005c5f6c; 0x005fc4c4
            }
            g_pEverQuest->Who(buf1); // 0x0052f614
            return 1;
        } else if (((void*)pWnd) == (void*)FriendsList) {
            if (DeleteButton) DeleteButton->IsEnabled = 1;
            return 0;
        } else if (((void*)pWnd) == (void*)IgnoreList) {
            if (IgnoreDeleteButton) IgnoreDeleteButton->IsEnabled = 1;
            return 0;
        } else if (((void*)pWnd) == (void*)AddButton) {
            AddFriend(); return 1; // 0x0041c6b2
        } else if (((void*)pWnd) == (void*)IgnoreAddButton) {
            AddIgnore(); return 1; // 0x0041c7ba
        } else if (((void*)pWnd) == (void*)DeleteButton) {
            if (friendSel != -1)
                do_friends(g_pSelf, friendName.operator char*());   // 0x004f5a37
            UpdateFriendsList(); // 0x0041c56b
            return 1;
        } else if (((void*)pWnd) == (void*)IgnoreDeleteButton) {
            if (ignoreSel != -1)
                do_ignore(g_pSelf, ignoreName.operator char*());   // 0x004fc7d6
            UpdateIgnoreList(); // 0x0041c5d6
            return 1;
        } else if (((void*)pWnd) == (void*)ContactButton) {
            CChatWindow* cw;
            if (friendSel != -1 && g_pChatManager != 0   // 0x0063d5d0
                && (cw = (CChatWindow*)(g_pChatManager->GetActiveChatWindow())) != 0) { // 0x0063d5d0; 0x0041114a
                char buf2[256];
                sprintf(buf2, "%s %s ",  // 0x005c5f6c; 0x005fc6dc
                    g_pStringTable->getString(STR_TELL_COMMAND, 0), // 0x007f9490; 0x00550efe
                    friendName.operator char*());
                cw->GetInputWnd()->SetWindowTextA(CXStr(buf2));   // 0x00414ce4
                ((CXWnd*)(cw->CWChatInput))->SetFocus(); // 0x00572290
                g_0x0079856c = 0;
            }
            return 1;
        }
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification((CXWnd*)(((void*)pWnd)), (*(unsigned int*)&msg), data); // 0x0056e920
}
