#include "CEditWnd.h"
#include "CButtonWnd.h"
#include <string.h>  // strcpy (the real C runtime header)
#include "CSidlScreenWnd.h"
#include "CSoulmarkWnd.h"
// 0x00433719 CSoulmarkWnd_WndNotification
// __thiscall, RET 12, SEH (__EH_prolog), this=ESI


char* __cdecl UTF8_truncate(char* str, int maxLen);   // definer's C++ declaration; 0x0055601a

#include "CXStr.h"
#include "CListWnd.h"
struct CXStr_sm {
    int rep;
    int   GetLength() { return rep ? *(int*)(rep + 8) : 0; }
    CXStr_sm(const CXStr_sm&);
    ~CXStr_sm() { if (rep) ((CXStr*)this)->FreeRep(rep); rep = 0; } // 0x00575dc0
};




#include "CTextEntryWnd.h"


#include "StringTable.h"



#define WF virtual void
#undef WF

int CSoulmarkWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x00433719
{
    if ((*(unsigned int*)&msg) == 9) {
        NameBuffer[0] = 0;
        PidBuffer[0] = 0;
        ((CSidlScreenWnd*)(this))->StoreIniVis(); // 0x005701e0
        return 0;
    }
    else if ((*(unsigned int*)&msg) == 6) {
        if (sender == MarkInput)
            return 0;
    }
    else if ((*(unsigned int*)&msg) == 0xd) {
        if (sender == MarkInput) {
            ((CButtonWnd*)WarnButton)->IsEnabled = (((CXStr_sm*)&MarkInput->GetWindowTextA())->GetLength() != 0);
            ((CButtonWnd*)PraiseButton)->IsEnabled = (((CXStr_sm*)&MarkInput->GetWindowTextA())->GetLength() != 0);
            return 0;
        }
    }
    else if ((*(unsigned int*)&msg) == 0x1f) {
        List->IsEnabled = 1;
        char f134 = Activated;
        if (f134 && (int)data) {
            int sel = List->GetCurSel(); // 0x00578e40
            if (sel != -1) {
                int idx = List->GetItemData(sel); // 0x00578e80
                sMark* mark = &Marks[idx];
                CXStr text = g_pTextEntryWnd->GetEntryText();   // 0x0063d694; 0x00437be4 (CTextEntryWnd.h; CXStr's inline destructor is CXStr_sm's)
                char* s = ((CXStr*)(&text))->operator char*(); // 0x00577e80
                UTF8_truncate(s, 0xff);   // 0x0055601a
                strcpy(mark->text, s);  // 0x005c63c0
                SaveMarks(); // 0x00433a9d
                Activate(); // 0x0043366a
            }
        }
    }
    else if ((*(unsigned int*)&msg) == 1) {
        if ((int)sender == (int)List) {
            FillFields(); // 0x00433afb
            return 0;
        }
        if ((int)sender == (int)(CButtonWnd*)WarnButton) {
            CXStr text = MarkInput->GetSTMLSafeText();   // 0x005a4590 (direct: the definer's CXStr result; CXStr's inline destructor is CXStr_sm's)
            if (((CXStr_sm*)&text)->GetLength() > 0) {
                AddMark(2, &NameBuffer[0], &PidBuffer[0], ((CXStr*)(&text))->operator char*()); // 0x00577e80 ; 0x00433ea5
            }
        }
        else if ((int)sender == (int)(CButtonWnd*)PraiseButton) {
            CXStr text = MarkInput->GetSTMLSafeText();   // 0x005a4590 (direct: the definer's CXStr result; CXStr's inline destructor is CXStr_sm's)
            if (((CXStr_sm*)&text)->GetLength() > 0) {
                AddMark(1, &NameBuffer[0], &PidBuffer[0], ((CXStr*)(&text))->operator char*()); // 0x00577e80 ; 0x00433ea5
            }
        }
        else if ((int)sender == (int)Remove) {
            int sel = List->GetCurSel(); // 0x00578e40
            if (sel != -1) {
                int idx = List->GetItemData(sel); // 0x00578e80
                Marks[idx].category = 0;
                SaveMarks(); // 0x00433a9d
                Activate(); // 0x0043366a
            }
        }
        else if ((int)sender == (int)Edit) {
            int sel = List->GetCurSel(); // 0x00578e40
            if (sel != -1) {
                int idx = List->GetItemData(sel); // 0x00578e80
                sMark* mark = &Marks[idx];
                g_pTextEntryWnd->Activate(   // 0x0063d694; Activate 0x00437958
                    (CXWnd*)this, 0, g_pStringTable->getString(STR_PLEASE_ENTER_NEW_TEXT_FOR_SOULMARK, 0), // 0x007f9490; 0x00550efe
                    0, 0xff, mark->text);
                List->IsEnabled = 0;
            }
        }
        else if ((int)sender == (int)Done) {
            Deactivate();
            NameBuffer[0] = 0;
            PidBuffer[0] = 0;
            ((CSidlScreenWnd*)(this))->StoreIniVis(); // 0x005701e0
        }
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, (int)(*(unsigned int*)&msg), data); // 0x0056e920
}
