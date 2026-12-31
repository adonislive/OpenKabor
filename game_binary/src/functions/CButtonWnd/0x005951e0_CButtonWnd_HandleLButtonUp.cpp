#include "CButtonWnd.h"
// 0x005951e0 CButtonWnd::HandleLButtonUp (Zeal hooks it as ButtonClick, ui_manager.cpp:644): unchecks the button; released inside it,
// selects it in its radio group and notifies the parent (1); then the window manager's capture of it ends. The group's
// selection is set to -1 through a volatile cast, so that store is not moved.

#include "CXWndManager.h"
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXWnd.h"

struct PieceArray_HLU {
    void** data;       // +0
    int count;         // +4
    void** GetValueByIndex(int idx) {
        if (idx < count && idx >= 0 && data)
            return data + idx;
        return data;
    }
};

struct ButtonGroup_HLU {
    char pad_0[8];
    PieceArray_HLU arr;          // +8 (data+count)
    char pad_10[0x18 - 0x10];
    int selectedIdx;             // +0x18
};



// vtable[33] @ 0x84 = WndNotification


#pragma optimize("t", on)
int CButtonWnd::HandleLButtonUp(int x, int y, unsigned int eventInfo)   // 0x005951e0
{
    if (MouseButtonState & 1) {
        CXRect r = GetScreenRect(); // 0x005751c0
        unsigned int hi = (*(volatile unsigned int*)&eventInfo) >> 16;
        SetCheck(false); // 0x00595790

        if (x >= r.left && x < r.right && y >= r.top && y < r.bottom && hi != 1) {
            ButtonGroup_HLU* group = (ButtonGroup_HLU*)RadioGroup;   // left on purpose: CRadioGroup.h declares the group only to +0x10 (no button list at +0x08 as an array, no selection at +0x18), so the group is read through this file's ButtonGroup_HLU
            if (group) {
                *(volatile int*)&group->selectedIdx = -1;
                for (int i = 0; i < group->arr.count; i++) {
                    CButtonWnd* btn = *(CButtonWnd**)group->arr.GetValueByIndex(i);
                    if (btn == this) {
                        CButtonWnd* btn2 = *(CButtonWnd**)group->arr.GetValueByIndex(i);
                        btn2->SetCheck(true); // 0x00595790
                        group->selectedIdx = i;
                    } else {
                        CButtonWnd* btn2 = *(CButtonWnd**)group->arr.GetValueByIndex(i);
                        btn2->SetCheck(false); // 0x00595790
                    }
                }
            }

            CXWnd* cb = ParentWnd;
            if (cb && IsEnabled) {
                cb->WndNotification(this, 1, 0);
            }
        }

        CXWndManager* mgr = *g_ppCXWndManager;   // 0x00809c34
        if (mgr->ActiveWnd == this) {
            if (--mgr->ActiveWndCount <= 0)
                mgr->ActiveWnd = 0;
        }
        MouseButtonState &= ~1;
    }
    return 0;
}
#pragma optimize("", on)
