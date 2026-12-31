#include <stdio.h>  // sprintf (the real C runtime header)

// 0x005a11d0 CXWndManager::SetGlobalAlpha (Mac, MMOBUGS EQClasses.h:5128 void SetGlobalAlpha(unsigned char); our earlier name:
// SetGlobalAlphaForAllWindows): when it changes, sets every top-level window's UnfadedAlpha and saves it in the UI ini file ("Main",
// "GlobalAlpha")
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa

#include "CXWnd.h"
#include "CXWndManager.h"
#pragma optimize("t", on)
void CXWndManager::SetGlobalAlpha(unsigned char newAlpha) {   // 0x005a11d0
    char buf[256];
    unsigned char currentAlpha = GetGlobalAlpha();   // 0x005a1270
    if (newAlpha == currentAlpha)
        return;
    int count = Windows.count;
    for (int i = 0; i < count; i++) {
        if (!Windows[i]->ParentWnd) {
            Windows[i]->UnfadedAlpha = newAlpha;
        }
    }
    sprintf(buf, "%d", newAlpha);  // 0x005c5f6c; 0x005fb348
    SaveToUIIniFile((char*)("Main"), "GlobalAlpha", buf);  // 0x004374fa; 0x006044c0; 0x0062b524
}
#pragma optimize("", on)
