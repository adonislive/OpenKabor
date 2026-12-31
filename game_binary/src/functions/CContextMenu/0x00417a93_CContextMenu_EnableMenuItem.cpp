#include "CListWnd.h"

// 0x00417a93 CContextMenu_EnableMenuItem
// thiscall, RET 8 (2 stack params), Mac: CContextMenu::EnableMenuItem(int, bool)
// CMP byte [enable], 1; JNZ -> parameter treated as int, compared as byte


#include "CContextMenu.h"
void CContextMenu::EnableMenuItem(int index, int enable)   // 0x00417a93
{
    (((CListWnd*)this)->*(void (CListWnd::*)(int, int))&CListWnd::EnableLine)(index, enable);   // 0x00579f90 (definer takes bool)
    if ((unsigned char)enable == 1) {
        SetItemColor(index, 1, (unsigned int)-1); // 0x00579eb0
        SetItemColor(index, 2, (unsigned int)-1); // 0x00579eb0
    } else {
        unsigned int grayColor = 0xFF808080;
        SetItemColor(index, 1, grayColor); // 0x00579eb0
        SetItemColor(index, 2, grayColor); // 0x00579eb0
    }
}
