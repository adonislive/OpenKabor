#include <stdio.h>  // sprintf (the real C runtime header)

// 0x005a1110 CXWndManager::SetGlobalFadeDelay (Mac, MMOBUGS EQClasses.h:5129 void SetGlobalFadeDelay(unsigned long)): when it changes, sets
// every top-level window's FadeDelay and saves it in the UI ini file ("Main", "GlobalFadeDelay")
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa

#include "CXWnd.h"
#include "CXWndManager.h"
#pragma optimize("t", on)
void CXWndManager::SetGlobalFadeDelay(unsigned long delayMs) {   // 0x005a1110
    char buf[256];
    unsigned long currentDelay = GetGlobalFadeDelay();   // 0x005a11b0
    if (delayMs == currentDelay)
        return;
    int count = Windows.count;
    for (int i = 0; i < count; i++) {
        if (!Windows[i]->ParentWnd) {
            Windows[i]->FadeDelay = delayMs;
        }
    }
    sprintf(buf, "%d", delayMs);  // 0x005c5f6c; 0x005fb348
    SaveToUIIniFile((char*)("Main"), "GlobalFadeDelay", buf);  // 0x004374fa; 0x006044c0; 0x0062b514
}
#pragma optimize("", on)
