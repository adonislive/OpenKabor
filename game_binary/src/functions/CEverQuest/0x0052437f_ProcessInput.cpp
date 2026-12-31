extern "C" int g_0x00799770; // best guess: languageId; C, decided for this address
#include "CIMEManager.h"
#include "EQMisc.h"   // g_LocaleIndex

// 0x0052437f ProcessInput
// Ours. The old label and file name were ProcessMouseAndGetKey, Zeal's hook name for it (camera_mods.cpp:714); Zeal's handle
// MessageEvent (game_functions.h:122) and MMOBUGS's ProcessGameEvents (eqgame.h:216) are their names for their own calls, and PPC
// has no function for it.
void __cdecl ProcessMouseEvent();   // definer's C++ declaration; 0x00525db4
void __cdecl EventThread(void*);   // definer's C++ declaration; 0x00558d39
int __cdecl FlushKey();   // the definer's name (0x0055afb3_FlushKey.cpp)
int __cdecl ProcessKeyboardInput();   // 0x0055afe2


int __cdecl ProcessInput()   // 0x0052437f
{
    if (g_LocaleIndex && g_pImeManager) {   // 0x00809dc0
        ProcessMouseEvent();   // 0x00525db4
 // ProcessMouseEvent
        char wasBefore = g_pImeManager->imeIsOff(); // 0x00809dc0; 0x005a8b70
        EventThread(0);   // 0x00558d39
 // EventThread
        char isNow = g_pImeManager->imeIsOff(); // 0x00809dc0; 0x005a8b70

        char justStarted;
        if (isNow && !wasBefore)
            justStarted = 1;
        else
            justStarted = 0;

        if (!isNow)
            return 0;
        if (justStarted) {
            FlushKey();   // 0x0055afb3
            return 0;
        }
    } else {
        ProcessMouseEvent();   // 0x00525db4
 // ProcessMouseEvent
    }
    ProcessKeyboardInput();   // 0x0055afe2
 // ProcessKeyboardInput
    return 0;
}
