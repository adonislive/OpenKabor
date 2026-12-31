#include "CContextMenu.h"
// 0x00417cdc CContextMenu_Deactivate -- CContextMenu virtual, slot after CListWnd::WndNotification 0x0057d090
// __thiscall, near RET (c3, 0 stack args). Body: this->Show(0, 1);
// Bytes: 6a 01 6a 00 e8 <rel CXWnd::Show> c3

#include "CXWnd.h"

void CContextMenu::Deactivate()   // 0x00417cdc
{
    Show(0, 1); // 0x00572310
}
