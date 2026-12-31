#include "CInventoryWnd.h"
#include "CAAWnd.h"
// 0x004216d7 CInventoryWnd_WndNotification
// __thiscall RET 12; this=ESI; EBX zero cache + loop counter




#include "CSkillsWnd.h"
#include "CSidlScreenWnd.h"
int CInventoryWnd::WndNotification(CXWnd* sender, unsigned int message, void* data)   // 0x004216d7
{
    if (Activated == 0)
        return 1;

    if (message == 1) {
        if ((int)sender == (int)DoneButton) {
            Deactivate();
        }
        if ((int)sender == (int)Destroy) {
            DestroyHeld(); // 0x00421637
        } else if ((int)sender == (int)Skills) {
            CInventoryWnd* p = (CInventoryWnd*)g_pSkillsWnd;   // 0x0063d5f8
            if (p->Activated != 0)
                p->Deactivate();
            else
                ((CSkillsWnd*)p)->Activate(); // 0x0043287a
        } else if ((int)sender == (int)AltAdvBtn) {
            CInventoryWnd* p = (CInventoryWnd*)g_pAAWnd;
            if (p->Activated != 0)
                p->Deactivate();
            else
                ((CAAWnd*)p)->Activate(); // 0x00401db9
        } else {
            for (int moneyIndex = 0; moneyIndex < 4; moneyIndex++) {
                if ((int)sender == (int)Money[moneyIndex]) {
                    ClickedMoneyButton(moneyIndex, -1); // 0x00421876
                }
            }
        }
    } else if (message == 0x1d) {
        if (MoneyButton != -1) {
            ClickedMoneyButton(MoneyButton, *((int*)data)); // 0x00421876
            MoneyButton = -1;
            return 0;
        }
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, message, ((int*)data)); // 0x0056e920
}
