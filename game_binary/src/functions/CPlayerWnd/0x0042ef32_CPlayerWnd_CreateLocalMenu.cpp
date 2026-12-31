#include "CPlayerWnd.h"
#include "CContextMenuManager.h"

// 0x0042ef32 CPlayerWnd::CreateLocalMenu (269 bytes)

#pragma optimize("s", on)

#include "CContextMenu.h"

#include "CXStr.h"



#include "StringTable.h"




void CPlayerWnd::CreateLocalMenu()   // 0x0042ef32
{
    Menu = 0;
    Menu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));

    Menu->AddMenuItem( // 0x00417910
        CXStr(g_pStringTable->getString(STR_WINDOW, 0)), // 0x007f9490; 0x00550efe
        g_pContextMenuManager->GetDefaultMenuIndex() - 0x80000000, // 0x004137c2
        0);
    Menu->AddSeparator(); // 0x00417a41

    CheckedItem = Menu->AddMenuItem( // 0x00417910
        CXStr(g_pStringTable->getString(STR_PET_DISPLAY, 0)), // 0x007f9490; 0x00550efe
        0x32,
        0);

    UpdateContextMenu(); // 0x0042f03f

    ContextMenu = g_pContextMenuManager->AddMenu(Menu); // 0x00417ed4
}
