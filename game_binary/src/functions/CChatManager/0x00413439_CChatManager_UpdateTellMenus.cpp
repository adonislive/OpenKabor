#include "CContextMenuManager.h"
#include "CChatManager.h"
#include "CChatWindow.h"
#include "CRaid.h"
// 0x00413439 CChatManager_UpdateTellMenus
// thiscall (RET 4), this=ESI

#include "Interlocked.h"

extern "C" char g_0x007ce45c[50][64];   // g_LastTell (EQMisc.h)

#include "CXStr.h"

#include "CContextMenu.h"
#include "EQMisc.h"   // g_FriendsList




void CChatManager::UpdateTellMenus(int chatWindow)   // 0x00413439
{
    int idx = ((CChatWindow*)chatWindow)->ContextMenu;   // chatWindow: the chat window (UpdateContextMenus 0x00412f9b passes it); reused below as a count
    CContextMenu* menu;
    if (idx < g_pContextMenuManager->MenuCount && idx >= 0)
        menu = g_pContextMenuManager->Menus[idx];
    else
        menu = 0;

    if (ReplyToMenu) {
        chatWindow = 0;
        ReplyToMenu->RemoveAllMenuItems(); // 0x00417a7f
        for (int i = 0; i < 0x32; i++) {
            char* p = g_LastTell[i];
            if (*p == 0) break;
            ReplyToMenu->AddMenuItem(CXStr(p), i + 0x1f4, 0); // 0x00417910
            chatWindow++;
        }
        (menu->*(void (CContextMenu::*)(int, char))&CContextMenu::EnableMenuItem)(ReplyToItem, (char)(chatWindow != 0));   // 0x00417a93 (definer takes int enable)
    }

    if (TellFriendMenu) {
        chatWindow = 0;
        TellFriendMenu->RemoveAllMenuItems(); // 0x00417a7f
        for (int i = 0; i < 0x1e; i++) {
            char* p = g_FriendsList[i];
            if (*p != 0) {
                TellFriendMenu->AddMenuItem(CXStr(p), i + 0x28a, 0); // 0x00417910
                chatWindow++;
            }
        }
        (menu->*(void (CContextMenu::*)(int, char))&CContextMenu::EnableMenuItem)(TellFriendItem, (char)(chatWindow != 0));   // 0x00417a93 (definer takes int enable)
    }

    if (TellRaidMenu) {
        int count = 0;
        TellRaidMenu->RemoveAllMenuItems(); // 0x00417a7f
        int memberIndex = 0;
        do {
            RaidMember* member = g_RaidInfo.GetRaidMemberAt(memberIndex); // 0x0049e620
            if (member) {
                TellRaidMenu->AddMenuItem(CXStr(member->Name), memberIndex + 0x226, 0); // 0x00417910
                count++;
            }
            memberIndex++;
        } while (memberIndex < 0x48);
        (menu->*(void (CContextMenu::*)(int, char))&CContextMenu::EnableMenuItem)(TellRaidItem, (char)(count != 0));   // 0x00417a93 (definer takes int enable)
    }
}
