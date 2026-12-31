#include "EQ_Main14.h"
#include "EQ_Main15.h"
#include "EQ_Note.h"   // the book's note (+0x571c)
// 0x0043f48a EQ_Book_draw

#include "EQ_Overlay.h"
struct RECT_t {
    int left;
    int top;
    int right;
    int bottom;
};

extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int);  // 0x005e32b0 SetRect


#include "EQ_Book.h"
#include "EQMisc.h"   // g_ScreenMode
void EQ_Book::draw()   // 0x0043f48a
{
    RECT_t local14;
    RECT_t local24;

    if (!IsActive()) // 0x0049cdab
        return;

    if (g_ScreenMode != 1) {
        Deactivate();
        return;
    }

    if (Item->IsBook != 0) {
        SetRect(&local14, 0, 0, 0x190, 0x140); // 0x005e32b0
        SetRect(&local24, 0x77, 0, 0x280, 0x1e0); // 0x005e32b0
        drawPartial(g_pMain15->OverlayHandle, (int)(&local14), (int)(&local24), 1); // 0x0046a173

        switch (PressedButton) {
        case 0:
            SetRect(&local14, 0, 0x154, 0x20, 0x173); // 0x005e32b0
            drawPartial(g_pMain15->OverlayHandle, (int)(&local14), (int)PageBackRect, 1); // 0x0046a173
            break;
        case 1:
            SetRect(&local14, 0x20, 0x154, 0x41, 0x173); // 0x005e32b0
            drawPartial(g_pMain15->OverlayHandle, (int)(&local14), (int)PageForwardRect, 1); // 0x0046a173
            break;
        case 2:
            SetRect(&local14, 1, 0x141, 0x30, 0x153); // 0x005e32b0
            drawPartial(g_pMain15->OverlayHandle, (int)(&local14), (int)CloseRect, 1); // 0x0046a173
            break;
        }
        drawBookText(); // 0x0043f654
        return;
    }

    SetRect(&local14, 0, 0, 0x190, 0x140); // 0x005e32b0
    SetRect(&local24, 0x77, 0, 0x280, 0x1e0); // 0x005e32b0
    drawPartial(g_pMain14->OverlayHandle, (int)(&local14), (int)(&local24), 1); // 0x0046a173
    if (PressedButton == 0) {
        SetRect(&local14, 1, 0x141, 0x30, 0x153); // 0x005e32b0
        drawPartial(g_pMain15->OverlayHandle, (int)(&local14), (int)PageBackRect, 1); // 0x0046a173
    }
    DrawBookPages(); // 0x0043f607
}
