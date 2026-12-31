#include "CSidlScreenWnd.h"
// 0x004377db CTextEntryWnd::CTextEntryWnd
// SEH cookie 0x005d9b9e / __EH_prolog
// Pattern: CSidlScreenWnd-derived ctor (twin: CNoteWnd 0x004293b6)
// /O1 + /GX

extern "C" int g_0x0062ffe0;  // EmptyStringValue


#include "CTextEntryWnd.h"
#include "CEditWnd.h"

// STAND-IN for CXStr until CXStr's own turn (choice T1 (c)): this file's existing complete CXStr,
// now `class` to match the forward declaration in CXWnd.h.
#include "CXStr.h"


// 0x004377db CTextEntryWnd::CTextEntryWnd
#include "CXWnd.h"
// 0x004377db
CTextEntryWnd::CTextEntryWnd(CXWnd* parent)   // 0x004377db, base CSidlScreenWnd ctor 0x0056e2b0
    : CSidlScreenWnd(parent, CXStr("TextEntryWnd"))
{
    Activated = 0;
    if (SidlPiece) {
        ((CSidlScreenWnd*)(this))->CreateChildren(); // 0x0056f4f0
        Entry = (CEditWnd*)((CSidlScreenWnd*)(this))->GetChildItem(CXStr("Entry")); // 0x00570320
        Prompt = (CXWnd*)((CSidlScreenWnd*)(this))->GetChildItem(CXStr("Prompt")); // 0x00570320
        OK = (CButtonWnd*)((CSidlScreenWnd*)(this))->GetChildItem(CXStr("OK")); // 0x00570320
        Cancel = (CButtonWnd*)((CSidlScreenWnd*)(this))->GetChildItem(CXStr("Cancel")); // 0x00570320
        ((CXWnd*)(this))->SetZLayer(199); // 0x00575690
        NotifyWnd = 0;
        MinLength = 1;
        MaxLength = 10;
        *(CXStr*)&TextRep = (const char*)&g_0x0062ffe0;   // CXStr::operator=(const char*) 0x00576190
    }
}
