#include "CIMEManager.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005a8d50 CIMEManager::getWindowHandle (MMOBUGS, Mac; our earlier stand-in: GetValPtr_t::getValueFromPointer): returns the window handle +0x00
HWND__* CIMEManager::getWindowHandle() const {   // 0x005a8d50
    return (HWND__*)hwnd;
}
