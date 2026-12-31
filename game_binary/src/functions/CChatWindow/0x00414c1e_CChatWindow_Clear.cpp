#include "CChatWindow.h"

// 0x00414c1e CChatWindow_Clear
// MMOBUGS's name at this address (eqgame.h:623, CChatWindow__Clear); Mac (__ZN11CChatWindow5ClearEv), PPC
// (Clear__11CChatWindowFv) and MMOBUGS's list (EQClasses.h:1153) too. Ours: DisplayChatBuffer. It sets the output's
// STML text to the empty string (SetSTMLText 0x00588e50), parses it (0x005869b0) and scrolls to the end.
// Caller: do_clearchat 0x004fdb05.
// No SEH frame, no params. CXStr local from g_0x0062ffe0 passed by value to SetSTMLText.
// Destructor declaration (no body) triggers MOV [ESP+0x10], ESP slot save pattern
// (matches CNoteWnd_Activate 0x004294f4).

extern "C" int g_0x0062ffe0;

#include "CStmlWnd.h"

#include "CXStr.h"



void CChatWindow::Clear()   // 0x00414c1e
{
    if (CWChatOutput) {
        CWChatOutput->SetSTMLText(CXStr((const char*)&g_0x0062ffe0), 1, 0); // 0x00588e50
        CWChatOutput->ForceParseNow();   // 0x005869b0
        CWChatOutput->SetVScrollPos(CWChatOutput->VScrollMax);
    }
}
