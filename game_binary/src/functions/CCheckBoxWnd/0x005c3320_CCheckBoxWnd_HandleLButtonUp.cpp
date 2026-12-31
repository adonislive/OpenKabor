#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer


#include "ArrayClass.h"
class CButtonWnd;

struct RadioGroup_hrbc {
    char pad_00[8];
    ArrayClass<CButtonWnd*> buttons;   // +0x08 the buttons
    int selected;              // +0x18
};


struct CCheckBoxWnd;


#include "CCheckBoxWnd.h"   // CButtonWnd (SetCheck 0x00595790) through its base
typedef void (CButtonWnd::*SetCheck_c)(char);   // re-typed to the char values these calls pass

#pragma optimize("t", on)
#include "CXWnd.h"
// 0x005c3320 CCheckBoxWnd::HandleLButtonUp (Mac, MMOBUGS EQClasses.h:1191): with the left button held, a release inside the window
// (CXWnd::GetScreenRect 0x005751c0) toggles the box from its state before the press (CButtonWnd::SetCheck 0x00595790) and, in a radio
// group, checks this box, unchecks the others and records it as selected, then notifies the parent window (code 1); outside it the box
// goes back to its state before the press. Then it gives up the mouse capture (the window manager's active window) and clears the
// button flag; returns 0, or -1 when the parent's notification fails. The real virtual, so the vtable slot reaches it.
int CCheckBoxWnd::HandleLButtonUp(int x, int y, unsigned int param3)   // 0x005c3320
{
    CCheckBoxWnd* const self = this;
    int errCode = -1;

    if (self->MouseButtonState & 1) {
        CXRect r = GetScreenRect(); // 0x005751c0

        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom) {
            SetCheck(self->PrevChecked == 0);   // 0x00595790
            RadioGroup_hrbc* group = (RadioGroup_hrbc*)self->RadioGroup;   // left on purpose: CRadioGroup.h declares the group only to +0x10 (no button list at +0x08 as an array, no selection at +0x18), so the group is read through this file's RadioGroup_hrbc
            if (group) {
                *(volatile int*)&group->selected = errCode;
                for (int i = 0; i < group->buttons.count; i++) {
                    CCheckBoxWnd* btn = (CCheckBoxWnd*)group->buttons[i];
                    if (btn == self) {
                        CCheckBoxWnd* btn2 = (CCheckBoxWnd*)group->buttons[i];
                        btn2->SetCheck(1);   // 0x00595790
                        group->selected = i;
                    } else {
                        CCheckBoxWnd* btn2 = (CCheckBoxWnd*)group->buttons[i];
                        btn2->SetCheck(0);   // 0x00595790
                    }
                }
            }

            CXWnd* cb = self->ParentWnd;
            if (cb) {
                if (cb->WndNotification(this, 1, 0) < 0)
                    goto done;
            }
        } else {
            (((CButtonWnd*)this)->*(SetCheck_c)&CButtonWnd::SetCheck)(self->PrevChecked);   // 0x00595790; cast kept on purpose (measured): without it the code differs
        }

        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        if (mgr->ActiveWnd == this) {
            if (--mgr->ActiveWndCount <= 0)
                mgr->ActiveWnd = 0;
        }
        self->MouseButtonState &= ~1;
    }
    errCode = 0;
done:
    return errCode;
}
#pragma optimize("", on)
