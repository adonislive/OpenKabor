#include "CContextMenu.h"

// 0x00417a41 CContextMenu_AddSeparator
#include "CXStr.h"
#include "CListWnd.h"
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
int CContextMenu::AddSeparator()   // 0x00417a41
{
    int row = AddString(g_0x0062ffe0, -1, 0, 0); // 0x005797a0; 0x0062ffe0
    SetItemData(row, 0x40000000); // 0x00579d70
    SeparatorCount++;
    return row;
}

// CGemsGameWnd functions
