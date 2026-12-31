#include "CContextMenuManager.h"
// 0x0041837e CContextMenuManager::CreateDefaultMenu — 726B, 244 instr, 40 calls
// SEH __EH_prolog (cookie 0x5d8cc2), __thiscall, this=ESI, /Os
// Builds 3 sub-menus and installs as the default context menu hierarchy

#pragma optimize("s", on)

#include "CContextMenu.h"

#include "CXStr.h"



#include "StringTable.h"



void CContextMenuManager::CreateDefaultMenu()   // 0x0041837e
{
    CContextMenu* menu1 = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
    menu1->AddMenuItem(CXStr(g_pStringTable->getString(STR_TEXTURE, 0)), 0xa, 0); // 0x007f9490; 0x00550efe ; 0x00417910
    menu1->AddMenuItem(CXStr(g_pStringTable->getString(STR_TINT_COLOR, 0)), 0xb, 0); // 0x007f9490; 0x00550efe ; 0x00417910
    int idx1 = AddMenu(menu1); // 0x00417ed4

    CContextMenu* menu2 = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
    menu2->AddMenuItem(CXStr(g_pStringTable->getString(STR_NORMAL_LEVEL, 0)), 0xc, 0); // 0x007f9490; 0x00550efe ; 0x00417910
    menu2->AddMenuItem(CXStr(g_pStringTable->getString(STR_FADED_LEVEL, 0)), 0xd, 0); // 0x007f9490; 0x00550efe ; 0x00417910
    int idx2 = AddMenu(menu2); // 0x00417ed4

    CContextMenu* menu3 = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
    BackgroundItem = menu3->AddMenuItem(CXStr(g_pStringTable->getString(STR_BACKGROUND, 0)), idx1 + 0x80000000U, 0); // 0x007f9490; 0x00550efe ; 0x00417910
    menu3->AddMenuItem(CXStr(g_pStringTable->getString(STR_ALPHA, 0)), idx2 + 0x80000000U, 0); // 0x007f9490; 0x00550efe ; 0x00417910
    menu3->AddSeparator(); // 0x00417a41
    LockItem = menu3->AddMenuItem(CXStr(g_pStringTable->getString(STR_LOCK, 0)), 0x10, 0); // 0x007f9490; 0x00550efe ; 0x00417910
    menu3->AddSeparator(); // 0x00417a41
    MinimizeItem = menu3->AddMenuItem(CXStr(g_pStringTable->getString(STR_MINIMIZE, 0)), 0xe, 0); // 0x007f9490; 0x00550efe ; 0x00417910
    menu3->AddSeparator(); // 0x00417a41
    CloseItem = menu3->AddMenuItem(CXStr(g_pStringTable->getString(STR_CLOSE, 0)), 0xf, 0); // 0x007f9490; 0x00550efe ; 0x00417910
    DefaultMenuIndex = AddMenu(menu3); // 0x00417ed4
}
