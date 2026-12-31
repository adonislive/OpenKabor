#include "CSoulmarkWnd.h"
#include "CSidlScreenWnd.h"

// 0x0043366a CSoulmarkWnd_Activate
// MMOBUGS's list's name only (EQClasses.h:4117, void Activate(void), public; EQClasses.cpp:2633); Mac and PPC have no
// such name. Ours: ResetAndShowSoulmarkWindow. It clears the window (Clear 0x00433cfb), shows it, sets Activated, stores
// its ini visibility (StoreIniVis 0x005701e0), and asks again for the stored player's marks (Inquire 0x00433e1d).
// Callers: Activate(char*, char*) 0x004336ab, WndNotification 0x00433719 (two calls), AddMark 0x00433ea5.

#include "CXWnd.h"



void CSoulmarkWnd::Activate()   // 0x0043366a
{
    Clear(); // 0x00433cfb
    Show(1, 1); // 0x00572310
    Activated = 1;
    ((CSidlScreenWnd*)(this))->StoreIniVis(); // 0x005701e0
    if (NameBuffer[0])
        Inquire(NameBuffer, PidBuffer); // 0x00433e1d
}
