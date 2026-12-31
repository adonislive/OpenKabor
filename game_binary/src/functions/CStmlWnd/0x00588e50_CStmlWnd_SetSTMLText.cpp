#include "CStmlWnd.h"
#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)

// 0x00588e50 CStmlWnd::SetSTMLText (Mac, MMOBUGS SetSTMLText(CXStr, bool, SLinkInfo*)): sets the text's encoding to 1, adds a history
// entry (HistoryIndex + 1; AddLinkToHistory 0x00588be0 with the link record, or a default one, 0x00588fa0) or updates the current one
// (UpdateHistoryString 0x00588d10), resets the window's parse state (InitializeWindowVariables 0x00582450) and keeps the text in Text
#include "Interlocked.h"

#pragma optimize("yt", off)
#pragma optimize("t", on)


struct StmlPageEntry_0x588fa0 {
    int  f0;
    int  f4;
    CXStr text;
    int  fC;
    StmlPageEntry_0x588fa0();                                  // declared, body external
    StmlPageEntry_0x588fa0(const StmlPageEntry_0x588fa0& src) throw();   // declared, body external
};


typedef void (CStmlWnd::*AddLinkToHistory_c)(StmlPageEntry_0x588fa0, CXStr);   // left on purpose: called with this file's entry type (the definer's HistLink_8be0 layout, plus the ctor 0x00588fa0 / copy ctor this call needs)

void CStmlWnd::SetSTMLText(CXStr text, bool addToHistory, SLinkInfo* sourceData)   // 0x00588e50
{
    if (text.GetEncoding() != 1) {
        text.SetEncoding(1);
    }
    if (addToHistory) {
        ++HistoryIndex;
        if (!sourceData) {
            (this->*(AddLinkToHistory_c)&CStmlWnd::AddLinkToHistory)(StmlPageEntry_0x588fa0(), text);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        } else {
            (this->*(AddLinkToHistory_c)&CStmlWnd::AddLinkToHistory)(*(StmlPageEntry_0x588fa0*)sourceData, text);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        }
    } else {
        UpdateHistoryString(HistoryIndex, text); // 0x00588d10
    }
    InitializeWindowVariables(); // 0x00582450
    Text = text;
}
