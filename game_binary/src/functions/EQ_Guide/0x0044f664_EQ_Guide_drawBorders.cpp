#include "EQ_Main16.h"
#include "EQ_Button.h"
// 0x0044f664 EQ_Guide_drawBorders
// thiscall, this spilled to [ebp-4], void return

#include "EQ_Overlay.h"
struct RECT_b { int left; int top; int right; int bottom; };

extern "C" __declspec(dllimport) int __stdcall CopyRect(void* dst, void* src);
extern "C" __declspec(dllimport) int __stdcall SetRect(void* rect, int l, int t, int r, int b);



#include "EQ_Guide.h"
#include "EQMisc.h"   // g_ScreenMode
void EQ_Guide::drawBorders()   // 0x0044f664
{
    RECT_b r20;
    RECT_b r30;
    RECT_b r40;
    int width;
    int yBottom;
    EQ_Button* node;

    if (ShowBorders != 0) {
        for (node = Buttons; node != 0; node = node->Next) {
            CopyRect(&r20, (RECT_b*)ButtonRects[node->Id]);
            yBottom = r20.bottom - r20.top;
            width = (r20.right - r20.left) + 1 + (int)((char*)&width - (char*)&width);

            SetRect(&r30, 0, 0, width, 1);
            if (g_ScreenMode == 2 && g_viewport_right != 0x280)
                drawExplicit(g_pMain16->OverlayHandle, (int)(&r30), (int*)(&r20)); // 0x0046a109
            else
                drawPartial(g_pMain16->OverlayHandle, (int)(&r30), (int)(&r20), 1); // 0x0046a173

            SetRect(&r30, 0x27f, 0, 0x280, yBottom);
            if (g_ScreenMode == 2 && g_viewport_right != 0x280)
                drawExplicit(g_pMain16->OverlayHandle, (int)(&r30), (int*)(&r20)); // 0x0046a109
            else
                drawPartial(g_pMain16->OverlayHandle, (int)(&r30), (int)(&r20), 1); // 0x0046a173

            SetRect(&r30, 0, 0, width, 1);
            SetRect(&r40, r20.left, r20.bottom, 2000, 2000);
            if (g_ScreenMode == 2 && g_viewport_right != 0x280)
                drawExplicit(g_pMain16->OverlayHandle, (int)(&r30), (int*)(&r40)); // 0x0046a109
            else
                drawPartial(g_pMain16->OverlayHandle, (int)(&r30), (int)(&r40), 1); // 0x0046a173

            SetRect(&r30, 0x27f, 0, 0x280, yBottom);
            SetRect(&r40, r20.right, r20.top, 2000, 2000);
            if (g_ScreenMode == 2 && g_viewport_right != 0x280)
                drawExplicit(g_pMain16->OverlayHandle, (int)(&r30), (int*)(&r40)); // 0x0046a109
            else
                drawPartial(g_pMain16->OverlayHandle, (int)(&r30), (int)(&r40), 1); // 0x0046a173
        }
    }
}
