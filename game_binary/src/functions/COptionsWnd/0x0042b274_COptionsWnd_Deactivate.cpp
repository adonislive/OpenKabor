#include "CTabWnd.h"
// 0x0042b274 COptionsWnd_Deactivate
#include "CXWnd.h"
#include "COptionsWnd.h"
void COptionsWnd::Deactivate()   // 0x0042b274
{
    if (OptionsSubwindows) {
        CPageWnd* page = OptionsSubwindows->GetCurrentPage();   // 0x00593760
        RedirectDeactivateTo(page); // 0x0042b50f
    }
    ((CXWnd*)(this))->Show(0, 1); // 0x00572310
    Activated = 0;
}
