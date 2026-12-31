extern "C" unsigned char g_0x008092d8[];   // container of the data around 0x008092d8
#include "CFileSelectionWnd.h"
#include "CEditBaseWnd.h"
#include "EQMisc.h"   // g_bOleInitFailed
// 0x0041b276 CFileSelectionWnd_Activate
// MMOBUGS's list's name only (EQClasses.h:1898, void Activate(CXWnd*, int)); Mac and PPC have no CFileSelectionWnd. Ours:
// showFileSelectionDialog. It answers No to a dialog still open (Callback 0x0041b382), prints the COM-failure
// string when OLE initialization failed, stores the caller, fills the list (UpdateFileList 0x0041bd2d), clears
// the entry box and shows the window. Caller: CMusicPlayerWnd::WndNotification 0x0042898d (two calls).
// thiscall, ECX=this->ESI, callee-saved EBX(zero), ESI. EBP frame. RET 8.
// Modeled on twin 0x00437958 CTextEntryWnd::Activate (same TU idiom):
//   editWnd->SetWindowText(CXStr(...))  -> by-value temp + virtual vtable[0xec]
//   empty ~CXStr(){} generates MOV [EBP+8], ESP EH-frame op
//   then SetSel(0,-1); SetFocus().

extern "C" int g_0x0062ffe0;   // EmptyStringValue

extern "C" {
}

#include "CXStr.h"

#include "CXWnd.h"
#define VF virtual void
#undef VF



#include "StringTable.h"


#include "CEverQuest.h"


#pragma optimize("y", off)
void CFileSelectionWnd::Activate(int parentWindowPtr, unsigned int displayFlags)   // 0x0041b276
{
    if (Activated != 0) {
        Callback(0); // 0x0041b382
    }

    if (g_bOleInitFailed != 0) {   // 0x008092db
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THE_COM_FAILED_TO_LOAD_WHICH, 0), 0xd, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
    }

    if (parentWindowPtr != 0) {
        CallerWnd = (CXWnd*)parentWindowPtr;
        int dlg = (int)FileList;
        if (dlg != 0) {
            if (displayFlags & 0x100)
                ((CXWnd*)dlg)->WindowStyleFlags |= 0x20000;
            else
                ((CXWnd*)dlg)->WindowStyleFlags &= ~0x20000;
        }
        UpdateFileList();   // 0x0041bd2d
        if ((CEditBaseWnd*)Entry != 0) {
            ((CEditBaseWnd*)Entry)->SetWindowTextA(CXStr((const char*)((int*)&g_0x0062ffe0)));
            ((CEditBaseWnd*)Entry)->SetSel(0, -1); // 0x005a74f0
            ((CXWnd*)((CEditBaseWnd*)Entry))->SetFocus(); // 0x00572290
        }
        UpdateButtons(); // 0x0041ba6a
        Show(1, 1); // 0x00572310
        Activated = 1;
    }
}
#pragma optimize("y", on)
