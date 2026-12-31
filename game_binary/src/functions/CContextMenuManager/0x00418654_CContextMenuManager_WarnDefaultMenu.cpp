#include "CXWnd.h"
// 0x00418654 CContextMenuManager_WarnDefaultMenu(CXWnd*) — 134B
// __thiscall, RET 4, this=ESI, EDI=pWnd, EBX=menu

#include "CContextMenu.h"
typedef void (CContextMenu::*EnableMenuItem_c)(int, char);   // CContextMenu.h's EnableMenuItem(int, int) 0x00417a93, re-typed to the char values these calls pass


#pragma optimize("y", on)
#include "CContextMenuManager.h"
void CContextMenuManager::WarnDefaultMenu(CXWnd* pWnd)   // 0x00418654 (CXWnd*: Mac, MMOBUGS's list; ours was void*)
{
    if (pWnd) {
        CContextMenu* menu = Menus[DefaultMenuIndex];

        (menu->*(EnableMenuItem_c)&CContextMenu::EnableMenuItem)(BackgroundItem, ~(char)(pWnd->WindowStyleFlags >> 10) & 1);   // 0x00417a93; cast kept on purpose (measured): without it the code differs
        (menu->*(EnableMenuItem_c)&CContextMenu::EnableMenuItem)(MinimizeItem, (char)(pWnd->WindowStyleFlags >> 5) & 1);   // 0x00417a93; cast kept on purpose (measured): without it the code differs
        (menu->*(EnableMenuItem_c)&CContextMenu::EnableMenuItem)(CloseItem, (char)(pWnd->WindowStyleFlags >> 3) & 1);   // 0x00417a93; cast kept on purpose (measured): without it the code differs
        menu->CheckMenuItem(LockItem, pWnd->IsLocked, 0); // 0x00417ae8
        (menu->*(EnableMenuItem_c)&CContextMenu::EnableMenuItem)(LockItem, pWnd->LockEnable);   // 0x00417a93; cast kept on purpose (measured): without it the code differs
    }
}
#pragma optimize("", on)
