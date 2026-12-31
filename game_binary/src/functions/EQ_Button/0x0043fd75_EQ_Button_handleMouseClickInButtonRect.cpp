
// 0x0043fd75 EQ_Button_handleMouseClickInButtonRect
// Our code's name. Mac (__ZN9EQ_Button3hitEP8tagPOINT) and PPC (hit__9EQ_ButtonFP8tagPOINT) call it hit; kept as a
// note, since ours says what it does: a click inside Rect toggles or sets State, and the button redraws.
// thiscall, 1 stack param (POINT*), returns bool-as-int

#include "EQ_Button.h"
struct POINT_t {
    int x;
    int y;
};

struct RECT_t {
    int left, top, right, bottom;
};

extern "C" __declspec(dllimport) int __stdcall PtInRect(RECT_t*, POINT_t);

#pragma optimize("s", on)

int EQ_Button::handleMouseClickInButtonRect(int* pt)   // 0x0043fd75
{
    if (PtInRect((RECT_t*)Rect, *((POINT_t*)pt))) {
        if (Mode == 0) {
            State = State ^ 1;
        } else {
            if (State == 0) {
                State = 1;
            }
        }
        draw(); // 0x0043fd44
        return 1;
    }
    return 0;
}
