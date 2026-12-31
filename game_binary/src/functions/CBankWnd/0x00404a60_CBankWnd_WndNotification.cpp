#include "CQuantityWnd.h"
#include "CInventoryWnd.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "CBankWnd.h"

// 0x00404a60 CBankWnd::WndNotification (140 bytes)
#include "CEverQuest.h"
int CBankWnd::WndNotification(CXWnd* controlId, unsigned int notificationType, void* notificationData)   // 0x00404a60
{
    if (!Activated) return 1;
    if (notificationType == 1) {
        if ((int)controlId == (int)DoneButton) {
            g_pEverQuest->LeaveBankMode(1); // 0x00528c88
            return 0;
        }
        for (int i = 0; i < 4; i++) {
            if ((int)controlId == (int)Money[i]) {
                ClickedMoneyButton(i, -1); // 0x00404aec
                return 0;
            }
        }
    } else if (notificationType == 0x1d) {
        if (SelectedMoneyType != -1) {
            ClickedMoneyButton(SelectedMoneyType, *((int*)notificationData)); // 0x00404aec
            SelectedMoneyType = -1;
            return 0;
        }
    }
    return CSidlScreenWnd::WndNotification(controlId, notificationType, notificationData);   // 0x0056e920 (the base-class member, called directly)
}
