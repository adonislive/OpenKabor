#include "CGroupWnd.h"
#include "CContextMenuManager.h"

// 0x0041f30d CGroupWnd::CreateLocalMenu (269 bytes)

#pragma optimize("s", on)

#include "CContextMenu.h"

#include "CXStr.h"



#include "StringTable.h"




void CGroupWnd::CreateLocalMenu()   // 0x0041f30d
{
    LocalMenu = 0;
    LocalMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));

    LocalMenu->AddMenuItem( // 0x00417910
        CXStr(g_pStringTable->getString(STR_WINDOW, 0)), // 0x007f9490; 0x00550efe
        g_pContextMenuManager->GetDefaultMenuIndex() - 0x80000000, // 0x004137c2
        0);
    LocalMenu->AddSeparator(); // 0x00417a41

    ShowPetsMenuItem = LocalMenu->AddMenuItem( // 0x00417910
        CXStr(g_pStringTable->getString(STR_PET_DISPLAY, 0)), // 0x007f9490; 0x00550efe
        0x32,
        0);

    UpdateContextMenu(); // 0x0041f41a

    ContextMenu = g_pContextMenuManager->AddMenu(LocalMenu); // 0x00417ed4
}
