#include "EQ_Main10.h"
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x00453856 EQ_Main_DrawArrowPair

#include "EQ_Main.h"
struct tagRECT { long left; long top; long right; long bottom; };
typedef tagRECT RECT;

extern "C" __declspec(dllimport) int __stdcall SetRect(RECT* lprc, int xLeft, int yTop, int xRight, int yBottom);

struct EQ_Image_dap;

struct EQ_Image_header_dap {
    int field_0;
    RECT rect;
};

extern "C" EQ_Image_header_dap* g_0x00795584;
extern "C" EQ_Image_dap*        g_0x00795a10;
extern "C" EQ_Image_dap*        g_0x00795a14;

struct EQ_Image_dap {
};

void EQ_Main::DrawArrowPair(int leftArrowId, int rightArrowId)   // 0x00453856
{
    if (PressedAction == leftArrowId) {
        ((EQ_Image*)(g_0x00795a10))->draw(  (tagRECT*)(
            (int*)(ScreenRects[CurrentScreen][leftArrowId])),
            1);
    } else {
        g_0x00795584->field_0 = g_pMain10->OverlayHandle;  // 0x007f954c
        SetRect(&g_0x00795584->rect, 0x78, 0xed, 0x8c, 0xf9);
        ((EQ_Image*)(((EQ_Image_dap*)g_0x00795584)))->draw(  (tagRECT*)(
            (int*)(ScreenRects[CurrentScreen][leftArrowId])),
            1);
    }

    if (PressedAction == rightArrowId) {
        ((EQ_Image*)(g_0x00795a14))->draw(  (tagRECT*)(
            (int*)(ScreenRects[CurrentScreen][rightArrowId])),
            1);
    } else {
        g_0x00795584->field_0 = g_pMain10->OverlayHandle;  // 0x007f954c
        SetRect(&g_0x00795584->rect, 0xcb, 0xed, 0xdf, 0xf9);
        ((EQ_Image*)(((EQ_Image_dap*)g_0x00795584)))->draw(  (tagRECT*)(
            (int*)(ScreenRects[CurrentScreen][rightArrowId])),
            1);
    }
}
