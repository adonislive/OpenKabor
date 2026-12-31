#include "CXWnd.h"
#include "CSidlScreenWnd.h"
#include "CColorPickerWnd.h"
#include "CButtonWnd.h"
// 0x00415241 CColorPickerWnd_WndNotification
// __thiscall, RET 0xc (3 stack args), this=ESI, EBP frame
// WndNotification override: dispatch on message (9/13/6/1)


// 0x00415241 (the real virtual, so the vtable slot reaches it)
int CColorPickerWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x00415241
{
    CColorPickerWnd* const self = this;
    if (self->Activated == 0)
        return 0;

    if (msg == 9) {
        self->Deactivate();
    }
    else if (msg == 13) {
        if (sender == (CXWnd*)self->RedSlider) {
            UpdateEditWndFromSlider(self->RedSlider, self->RedSliderInput, &self->RedValue); // 0x00415447
        }
        else if (sender == (CXWnd*)self->GreenSlider) {
            UpdateEditWndFromSlider(self->GreenSlider, self->GreenSliderInput, &self->GreenValue); // 0x00415447
        }
        else if (sender == (CXWnd*)self->BlueSlider) {
            UpdateEditWndFromSlider(self->BlueSlider, self->BlueSliderInput, &self->BlueValue); // 0x00415447
        }
        else if (sender == (CXWnd*)self->RedSliderInput || sender == (CXWnd*)self->GreenSliderInput || sender == (CXWnd*)self->BlueSliderInput) {
            CheckMaxEditWnd();   // 0x0041506c
        }
        UpdateCurrentColor(); // 0x00415032
        return 0;
    }
    else if (msg == 6) {
        if (sender == (CXWnd*)self->RedSliderInput) {
            UpdateSliderFromEditWnd(self->RedSlider, self->RedSliderInput, &self->RedValue); // 0x00415488
        }
        else if (sender == (CXWnd*)self->GreenSliderInput) {
            UpdateSliderFromEditWnd(self->GreenSlider, self->GreenSliderInput, &self->GreenValue); // 0x00415488
        }
        else if (sender == (CXWnd*)self->BlueSliderInput) {
            UpdateSliderFromEditWnd(self->BlueSlider, self->BlueSliderInput, &self->BlueValue); // 0x00415488
        }
        UpdateCurrentColor(); // 0x00415032
        return 0;
    }
    else if (msg == 1) {
        if (sender == (CXWnd*)self->AcceptButton) {
            UpdateSliderFromEditWnd(self->RedSlider, self->RedSliderInput, &self->RedValue); // 0x00415488
            UpdateSliderFromEditWnd(self->GreenSlider, self->GreenSliderInput, &self->GreenValue); // 0x00415488
            UpdateSliderFromEditWnd(self->BlueSlider, self->BlueSliderInput, &self->BlueValue); // 0x00415488
            UpdateCurrentColor(); // 0x00415032
            if (self->CallerWnd) {
                int color = self->RedValue;
                color |= 0xffffff00;
                color <<= 8;
                color |= (self->GreenValue & 0xff);
                color <<= 8;
                color |= (self->BlueValue & 0xff);
                self->CallerWnd->WndNotification(self, 0x1e, (void*)color);   // slot 33
                self->Deactivate();
            }
            return 0;
        }
        else {
            for (int i = 0; i < 15; i++) {
                if (sender == (CXWnd*)self->TCButton[i]) {
                    SetCurrentcolor(self->TCButton[i]->DecalTint); // 0x00414f87
                    return 0;
                }
            }
        }
    }
    return CSidlScreenWnd::WndNotification(sender, msg, data); // 0x0056e920
}
