#include "CXWnd.h"
#include <stdio.h>  // sprintf (the real C runtime header)
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa

// 0x005a1050 CXWndManager::SetGlobalFadeDuration (Mac, MMOBUGS EQClasses.h:5130 void SetGlobalFadeDuration(unsigned int)): when it changes, sets
// every top-level window's FadeDuration and saves it in the UI ini file ("Main", "GlobalFadeDuration")

#pragma optimize("t", on)
#include "CXWndManager.h"
void CXWndManager::SetGlobalFadeDuration(unsigned int newDuration) {   // 0x005a1050
    char buffer[256];
    unsigned int currentDuration = GetGlobalFadeDuration();   // 0x005a10f0
    if (newDuration != currentDuration) {
        int count = Windows.count;
        for (int i = 0; i < count; i++) {
            CXWnd* wnd = Windows[i];
            if (!wnd->ParentWnd) {
                Windows[i]->FadeDuration = newDuration;
            }
        }
        sprintf(buffer, "%d", newDuration);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile((char*)("Main"), "GlobalFadeDuration", buffer);  // 0x004374fa; 0x006044c0; 0x0062b500
    }
}
#pragma optimize("", on)
