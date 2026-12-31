#include "CDisplay.h"
#include "CXWndManager.h"
// 0x004a73cf CDisplay_CleanUpNewUI
// CleanUpNewUI - thiscall, 0 stack args


#include "CIMEManager.h"
// 0x004a73cf
void CDisplay::CleanUpNewUI() {
    CleanCharSelectUI(); // 0x004a6e5b
    CleanGameUI();   // 0x004a6ebc
    if (g_pImeManager) {   // 0x00809dc0
        CIMEManager* imeManager = g_pImeManager;   // 0x00809dc0
        if (imeManager) {
            imeManager->~CIMEManager(); // 0x005a8630
            ((void (__cdecl*)(int))::operator delete)((int)imeManager);  // 0x005c63b3; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        }
        g_pImeManager = 0;   // 0x00809dc0
    }
    CXWndManager* wndMgr = g_pCXWndManager;   // 0x00809db4
    if (wndMgr) {
        delete wndMgr;
        g_pCXWndManager = 0;   // 0x00809db4
    }
}
