#include "CIMEManager.h"
// 0x005a3860 CEditWnd::OnKillFocus (Mac, MMOBUGS): when the focus goes to another window, calls the IME manager's 0x005a8b40;
// then the base's OnKillFocus (CEditBaseWnd::OnKillFocus 0x005a7550)

#pragma optimize("t", on)



#include "CEditWnd.h"
// 0x005a3860
int CEditWnd::OnKillFocus(CXWnd* otherWnd)   // 0x005a3860 (int: CXWnd::OnKillFocus 0x00402317 returns int, it returns the base's result)
{
    if (this != ((void*)otherWnd) && g_pImeManager != 0) {   // 0x00809dc0
        g_pImeManager->turnImeOff(); // 0x00809dc0; 0x005a8b40
    }
    return CEditBaseWnd::OnKillFocus(otherWnd);   // 0x005a7550 (the base's, called directly)
}
