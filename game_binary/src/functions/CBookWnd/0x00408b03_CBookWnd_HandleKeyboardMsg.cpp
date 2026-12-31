#include "CXWnd.h"
#include "dinput.h"   // the DIK_ scan codes
#include "CBookWnd.h"

// 0x00408b03 CBookWnd_HandleKeyboardMsg


// 0x00408b03 (the real virtual, so the vtable slot reaches it)
int CBookWnd::HandleKeyboardMsg(unsigned int keyCode, unsigned int modifierKeys, bool isRepeat)   // 0x00408b03
{
    CBookWnd* const self = this;
    char ctrl = (modifierKeys >> 2) & 1;
    char shift = modifierKeys & 1;
    char alt = (modifierKeys >> 1) & 1;

    switch (keyCode) {
    case DIK_LEFT:
        if (!shift || alt || ctrl || !isRepeat || !self->LeftButton || self->LeftButton->IsEnabled == 0) goto def;
        self->CurrentPage -= 2;
        goto common;
    case DIK_RIGHT:
        if (!shift || alt || ctrl || !isRepeat || !self->RightButton || self->RightButton->IsEnabled == 0) goto def;
        self->CurrentPage += 2;
        goto common;
    }
def:
    return CXWnd::HandleKeyboardMsg(keyCode, modifierKeys, isRepeat); // 0x00574ea0
common:
    DisplayText(); // 0x00408719
    ShowButtons(); // 0x00408aa4
    return 1;
}
