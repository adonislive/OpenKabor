// 0x00421539 CInventoryWnd_Deactivate
#include "CXWnd.h"
#include "CInventoryWnd.h"
#include "CQuantityWnd.h"
// 0x00421539 (was the stand-in stub_0x00421539::HideInventoryWindow -- the real virtual Deactivate, so the vtable slot reaches it)
void CInventoryWnd::Deactivate()
{
    if (MoneyButton != -1) {
        CQuantityWnd* qty = g_pQuantityWnd;   // 0x0063d658
        if (qty->Activated) {
            qty->Deactivate();
        }
    }
    Activated = 0;
    ((CXWnd*)(this))->Show(0, 1); // 0x00572310
}
