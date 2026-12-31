#include <string.h>  // strcpy (the real C runtime header)
#include "CSocialEditWnd.h"
#include "CEditWnd.h"

// 0x00432efc CSocialEditWnd_ClickedAccept [t1]
// Mac (__ZN14CSocialEditWnd13ClickedAcceptEv), PPC (ClickedAccept__14CSocialEditWndFv) and MMOBUGS's list
// (EQClasses.h:4105, EQClasses.cpp:2609); ours: SaveSocialCommandData. It saves the edited social: the name, the five
// lines and the colour (SelectedIndex) from the edit boxes into g_Socials, and marks it changed (g_SocialDirty).
// Caller: WndNotification 0x00432e9d, when AcceptButton is clicked.
// SEH + 2 CXStr locals (one in if, one in for-loop) + strength-reduction loop
// vtable[0x114] = GetWindowText returning CXStr (via OUT param)
// vtable[0x88] = SaveOnClose (or similar) at end


#include "CXStr.h"
#include "EQMisc.h"   // EQSOCIAL, g_Socials
#define VF virtual void


#include "CEverQuest.h"


#undef VF

#pragma optimize("y", off)
void CSocialEditWnd::ClickedAccept()   // 0x00432efc
{
    if (NameInput) {
        strcpy(g_Socials[SocialLine + SocialPage * 12].Name,  // 0x005c63c0
                     NameInput->GetWindowTextA().operator char*()); // 0x00577e80
    }

    int walkIdx = 0;
    for (int offset = 0; offset < 0x500; offset += 0x100) {
        if (LineInput[walkIdx]) {
            strcpy(g_Socials[SocialLine + SocialPage * 12].Line[0] + offset,   // Left on purpose (measured): the line by its byte offset, as the loop steps it; as Line[walkIdx] the object's first code section is 332 bytes, not 328  // 0x005c63c0
                         (LineInput[walkIdx])->GetWindowTextA().operator char*()); // 0x00577e80
        }
        walkIdx++;
    }

    g_Socials[SocialLine + SocialPage * 12].Color = (char)SelectedIndex;
    g_SocialDirty[SocialPage][SocialLine] = 1;

    g_pEverQuest->saveCustom(); // 0x00548348
    Deactivate();
}
#pragma optimize("", on)
