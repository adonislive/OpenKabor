#include "CIMEManager.h"
// 0x005a3830 CEditWnd::OnSetFocus (Mac, MMOBUGS): when the focus comes from another window, calls the IME manager's 0x005a8b00 (with this window) and 0x005a8b20

#pragma optimize("t", on)


#include "CEditWnd.h"

// 0x005a3830 (the real virtual, so the vtable slot reaches it)
int CEditWnd::OnSetFocus(CXWnd* otherWnd) {   // 0x005a3830
    if (this == otherWnd) return 0;
    if (g_pImeManager == 0) return 0;   // 0x00809dc0
    g_pImeManager->setInputEditWnd(this); // 0x00809dc0; 0x005a8b00
    g_pImeManager->turnImeOn(); // 0x00809dc0; 0x005a8b20
    return 0;
}
