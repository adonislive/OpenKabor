// 0x00417e1b CContextMenuManager_RemoveMenu -- WRAP (menu==0->END, ebx prologue-save) + distinct reload
//   for the tail guard to BLOCK the jump-thread that merges the two if(menu) tests.
//   menu2 = menus[menuId] loaded before the store (CSE'd to menu/ESI, no extra load),
//   distinct IL node -> tail if(menu2) survives -> guard kept.

#include "CListWnd.h"


#include "CContextMenuManager.h"
#include "CContextMenu.h"
int CContextMenuManager::RemoveMenu(int menuId, char closeChildren)   // 0x00417e1b
{
    if (menuId > -1 && menuId < MenuCount) {
        CContextMenu* menu = Menus[menuId];
        if (menu) {
            CContextMenu* menu2 = Menus[menuId];
            int i = 0;
            if (OpenCount > 0) {
                int walkIdx = 0;
                do {
                    if (OpenMenus[walkIdx] == menu) Flush(); // 0x00418325
                    i++;
                    walkIdx++;
                } while (i < OpenCount);
            }
            Menus[menuId] = 0;
            int j;
            if (closeChildren && (j = 0, menu->Lines.count > 0)) {
                do {
                    int data = menu->GetItemData(j);
                    if (data & 0x80000000) {
                        RemoveMenu(data & 0x7fffffff, 1);   // 0x00417e1b (the class's own member, CContextMenuManager.h)
                    }
                    j++;
                } while (j < menu->Lines.count);
            }
            delete menu2;
        }
    }
    return 0;
}
