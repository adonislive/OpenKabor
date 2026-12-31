#include "CContextMenu.h"
#include "CXWnd.h"
#include "CContextMenuManager.h"




#include "CXWndManager.h"


int CContextMenuManager::PopupMenu(int menuIndex, int xPos, int yPos, CXWnd* parent)   // 0x0041822d (CXWnd*: Mac, MMOBUGS's list; ours was void*)
{
    HasChildren = 0;
    int i = 0;
    if (MenuCount > 0) {
        do {
            ((CContextMenu*)Menus[i])->HasSiblings = 0;
            i++;
        } while (i < MenuCount);
    }
    if (menuIndex < MenuCount && menuIndex > -1) {
        WarnDefaultMenu(parent); // 0x00418654
        NotifyWnd = parent;
        ActiveOpenIndex = 0;
        *(CContextMenu**)&OpenMenus[0] = (CContextMenu*)Menus[menuIndex];
        if ((CContextMenu*)OpenMenus[*(volatile int*)&ActiveOpenIndex] != 0) {   // qualified on purpose (measured): the plain read and a separate pointer local both change the code
            CXRect rect;
            rect.left = 0;
            rect.top = 0;
            rect.right = g_pCXWndManager->ScreenWidth;   // 0x00809db4
            rect.bottom = g_pCXWndManager->ScreenHeight;   // 0x00809db4
            ((CXWnd*)(this))->MoveAndInvalidate(rect); // 0x00573600
            BringToFront(1); // 0x00573a80
            ((CXWnd*)(this))->Show(1, 1); // 0x00572310
            ((CContextMenu*)((CContextMenu*)OpenMenus[ActiveOpenIndex]))->Activate(xPos, yPos, 0, 0); // 0x00417bf1
            OpenCount = 1;
            return 1;
        }
        ActiveOpenIndex = -1;
    }
    return 0;
}
