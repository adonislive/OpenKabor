#include "CChatWindow.h"
#include "CChatManager.h"

// 0x0041115f CChatManager_AddText
// Mac's, PPC's and MMOBUGS's list's name (__ZN12CChatManager7AddTextE5CXStrs, AddText__12CChatManagerF5CXStrs,
// EQClasses.h:1128); ours: ProcessChatMessage. It gives the text to the window that the channel of its colour
// (GetChannelFromColor 0x00411425) maps to, through AddOutputText 0x004139a2. Caller: CEverQuest::dsp_chat 0x00537f99.
// SEH function: __EH_prolog with CXStr by-value arg destruction in unwind
// 103B original. Previous best 77B (missing SEH state machine + CXStr dtor).
// Fix: CXStr by-value param with non-trivial dtor forces /GX SEH state writes.


#include "CXStr.h"



void CChatManager::AddText(CXStr msg, short channelID)   // 0x0041115f (short: Mac and PPC; ours was int)
{
    int idx = GetChannelFromColor(channelID);   // 0x00411425 (the class's own member)
    CChatWindow** slot = &ChannelMapWnd[idx];
    if (*slot) {
        ((CChatWindow*)((*slot)))->AddOutputText(msg, channelID); // 0x004139a2
    }
}
