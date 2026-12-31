#include "CChatManager.h"
#include "CEditWnd.h"

// 0x00425cf6 CItemDisplayWnd_WndNotification


#pragma optimize("", on)

#include "CXWnd.h"
#include "CItemDisplayWnd.h"
#include "CButtonWnd.h"
#include "CChatWindow.h"

int CItemDisplayWnd::WndNotification(CXWnd* sender, unsigned int message, void* data)   // 0x00425cf6
{
    if (message == 1 && sender == IconButton && ItemValid != 0 && Item.Unknown0DC == 0) {
        int* chatWnd = g_pChatManager->GetActiveChatWindow(); // 0x0063d5d0; 0x0041114a
        CEditWnd* editWnd = ((CChatWindow*)chatWnd)->CWChatInput;
        if (editWnd) {
            editWnd->AddItemTag(Item.ID, Item.Name); // 0x005a2920
            editWnd->SetFocus(); // 0x00572290
        }
    }
    return CSidlScreenWnd::WndNotification(sender, message, data);   // 0x0056e920 (virtual, called directly)
}
