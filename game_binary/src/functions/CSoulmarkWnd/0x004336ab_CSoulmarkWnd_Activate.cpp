#include "CSoulmarkWnd.h"

// 0x004336ab CSoulmarkWnd_Activate
// MMOBUGS's list's name only (EQClasses.h:4116, void Activate(char *,char *), public; EQClasses.cpp:2636, Activate1);
// Mac and PPC have no such name. Ours: Show(char*, char*), which hid CXWnd::Show 0x00572310 inside the class. The
// overload of Activate() 0x0043366a: it stores the player's name and PID, then calls it.
// Callers: Inquire 0x00433f34, Praise 0x00433fa6, Warn 0x0043404a.
// thiscall, 2 stack params (RET 8)

#include <string.h>  // strcpy (the real C runtime header)

void CSoulmarkWnd::Activate(char* targetName, char* targetPID)   // 0x004336ab
{
    strcpy(NameBuffer, targetName);  // 0x005c63c0
    strcpy(PidBuffer, targetPID);  // 0x005c63c0
    Activate(); // 0x0043366a
}
