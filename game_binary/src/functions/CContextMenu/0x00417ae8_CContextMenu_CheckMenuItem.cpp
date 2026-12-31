#include "CContextMenu.h"

// 0x00417ae8 CContextMenu_CheckMenuItem
// __EH_prolog SEH (cookie 0x5d8c72) + ternary CXStr conditional temp + copy ctor (LOCK INC) + do-while loop
// thiscall, RET 0xc (3 stack params): int itemIndex, char checked, char radioMode
// Twin: 0x00417910 CContextMenu_AddMenuItem

#include "Interlocked.h"

extern "C" int g_0x0062ffe0;   // EmptyString

#include "CXStr.h"

#include "CListWnd.h"

void CContextMenu::CheckMenuItem(int itemIndex, char checked, char radioMode)   // 0x00417ae8
{
    SetItemText(itemIndex, 0, // 0x00579dc0
        checked ? CXStr("*")   // 0x005fcbb8
                : CXStr((const char*)&g_0x0062ffe0));
    if (radioMode == 1) {
        int count = Lines.count;
        for (int i = 0; i < count; i++) {
            if (i != itemIndex) {
                SetItemText(i, 0, CXStr((const char*)&g_0x0062ffe0)); // 0x00579dc0
            }
        }
    }
}
