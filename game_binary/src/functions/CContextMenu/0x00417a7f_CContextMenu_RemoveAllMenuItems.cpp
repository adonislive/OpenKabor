#include "CContextMenu.h"


// 0x00417a7f CContextMenu_RemoveAllMenuItems
void CContextMenu::RemoveAllMenuItems()   // 0x00417a7f
{
    DeleteAll();
    SeparatorCount = 0;
}
