
// 0x00437a7f CTextEntryWnd_Callback
#include "CXStr.h"

#define VF virtual void


#undef VF

#include "CTextEntryWnd.h"
#include "CEditWnd.h"

void CTextEntryWnd::Callback(bool bActive)   // 0x00437a7f
{
    if (bActive) {
        TextRep = Entry->GetWindowTextA();
    }
    if (NotifyWnd != 0) {
        NotifyWnd->WndNotification(this, 0x1f, (void*)(bActive != 0));
    }
    Deactivate();   // vtable slot 34
}
