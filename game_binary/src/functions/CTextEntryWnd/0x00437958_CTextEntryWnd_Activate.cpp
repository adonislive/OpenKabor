#include "CEditBaseWnd.h"

// 0x00437958 CTextEntryWnd::Activate
// Adding empty destructor to CXStr_te for EH frame setup (MOV [EBP+8], ESP)

extern "C" int g_0x0062ffe0;     // EmptyStringValue


#include "CXStr.h"

#define VF virtual void
#undef VF


#include "CTextEntryWnd.h"
#include "CEditWnd.h"


#pragma optimize("y", off)
#include "CXWnd.h"
void CTextEntryWnd::Activate(CXWnd* owner, int filterMode, char* prompt, int minLen, int maxLen, char* initial)   // 0x00437958
{
    NotifyWnd = owner;
    MinLength = minLen;
    MaxLength = maxLen;
    TextRep = (const char*)(&g_0x0062ffe0); // 0x00576190

    if (Prompt != 0) {
        Prompt->SetWindowTextA(CXStr((const char*)((int*)prompt)));
    }

    if (Entry != 0) {
        Entry->FilterMode = filterMode;
        Entry->SetWindowTextA(CXStr((const char*)((int*)initial)));
        Entry->SetMaxChars(maxLen); // 0x0040401c
        Entry->SetSel(0, -1); // 0x005a74f0
        Entry->SetFocus(); // 0x00572290
        TextRep = (const char*)(&g_0x0062ffe0); // 0x00576190
        UpdateButtons();                                   // UpdateButtons 0x00437b05
        ((CXWnd*)(this))->Center(); // 0x00574a80
        ((CXWnd*)(this))->Show(1, 1); // 0x00572310
        Activated = 1;
    } else {
        Callback(0);                                   // Callback 0x00437a7f
    }
}
#pragma optimize("y", on)
