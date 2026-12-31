#include "CChatManager.h"
// 0x00413598 CChatManager_GetAllVisibleText
// Mac's, PPC's and MMOBUGS's list's name (__ZN12CChatManager17GetAllVisibleTextE5CXStr,
// GetAllVisibleText__12CChatManagerF5CXStr, EQClasses.h:1123); ours: collectUIElementsText. It appends each window's
// visible output text and a separator line. Caller: do_report 0x004f3e8e.

#include "Interlocked.h"


#include "CXStr.h"

#include "CStmlWnd.h"
#include "CChatWindow.h"


CXStr CChatManager::GetAllVisibleText(CXStr accum)   // 0x00413598
{
    CXStr emptyText;
    int i;

    for (i = 0; i < ChatWindowCount; i++) {
        if (ChatWindows[i] != 0) {
            accum += (const char*)(ChatWindows[i]->GetOutputWnd()->GetVisiableText(emptyText, ChatWindows[i]->CWChatOutput->GetClientRect()).operator char*());   // 0x004137bb ; 0x00586090
            accum += "\n===================================\n";   // 0x005fc68c
        }
    }

    return accum;
}
