#include "CXWnd.h"
#include <stdio.h>  // sprintf (the real C runtime header)
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa

// 0x005a1290 CXWndManager::SetGlobalFadeToAlpha (Mac, MMOBUGS EQClasses.h:5131 void SetGlobalFadeToAlpha(unsigned char); our earlier name:
// SetGlobalFadeAlpha): when it changes, sets every top-level window's FadedAlpha, refades it (Refade 0x00573550) and turns its fading
// on, and saves it in the UI ini file ("Main", "GlobalFadeToAlpha")

#pragma optimize("t", on)
#include "CXWndManager.h"
void CXWndManager::SetGlobalFadeToAlpha(unsigned char newAlpha) {   // 0x005a1290
    char buffer[256];
    unsigned char currentAlpha = GetGlobalFadeToAlpha();   // 0x005a1370
    if (newAlpha != currentAlpha) {
        int count = Windows.count;
        for (int i = 0; i < count; i++) {
            CXWnd* wnd = Windows[i];
            if (!wnd->ParentWnd) {
                Windows[i]->FadedAlpha = newAlpha;
                Windows[i]->Refade(); // 0x00573550
                Windows[i]->Fades = 1;
            }
        }
        sprintf(buffer, "%d", newAlpha);  // 0x005c5f6c; 0x005fb348
        SaveToUIIniFile((char*)("Main"), "GlobalFadeToAlpha", buffer);  // 0x004374fa; 0x006044c0; 0x0062b530
    }
}
#pragma optimize("", on)
