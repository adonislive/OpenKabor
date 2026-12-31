#include "CContextMenu.h"

// 0x00417910 CContextMenu_AddMenuItem
// __EH_prolog SEH (cookie 0x5d8c38) + CXStr by-value PARAM + CXStr ctor temps + copy ctor (LOCK INC)
// thiscall, RET 0xc (3 stack params): CXStr str, int param2, char param3
// Twin: 0x004305fc CRaidWnd_RemovePlayerFromList

#include "Interlocked.h"

extern "C" int g_0x0062ffe0;   // EmptyString

#include "CXStr.h"

#include "CListWnd.h"
#include "CTextureFont.h"


int CContextMenu::AddMenuItem(CXStr str, unsigned int param2, char param3)   // 0x00417910
{
    int row = AddString(CXStr((const char*)&g_0x0062ffe0), -1, 0, 0); // 0x005797a0
    if (param3 == 1) {
        SetItemText(row, 0, CXStr("*")); // 0x00579dc0; 0x005fcbb8
    }
    SetItemText(row, 1, str); // 0x00579dc0
    int width = FontPointer->GetTextExtent(str) + 4;   // 0x005a48b0
    if (width > 400) {
        width = 400;
    }
    if (GetColumnWidth(1) < width) { // 0x00579090
        SetColumnWidth(1, width); // 0x00579120
    }
    if (param2 & 0x80000000) {
        SetItemText(row, 2, CXStr((const char*)">")); // 0x00579dc0; 0x005fbb8c
    }
    SetItemData(row, param2); // 0x00579d70
    EnableLine(row, 1); // 0x00579f90
    SeparatorCount++;
    return row;
}
