#include "EQ_Main3.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x004984f5 EQ_HSlider2_draw

#include "EQ_TextO.h"
#include "EQ_Button.h"
typedef long LONG;
#include "EQ_Overlay.h"
struct tagRECT { LONG left; LONG top; LONG right; LONG bottom; };
typedef struct tagRECT RECT;
typedef struct tagRECT* LPRECT;

// IAT imports
extern "C" __declspec(dllimport) int __stdcall SetRect(LPRECT lprc, int l, int t, int r, int b);  // 0x005e32b0 SetRect
extern "C" __declspec(dllimport) int __stdcall CopyRect(LPRECT dst, const RECT* src);              // 0x005e32ac CopyRect
#include "EQMisc.h"   // g_FontArial14
extern int g_0x0063d3b0;  // FontArial14
extern int g_0x008092e8;  // MouseX
extern int g_0x008092ec;  // MouseY



#include "EQ_Main.h"

struct ImgObj584 {
    int field_0;
    RECT rect_4;
};
extern "C" ImgObj584* g_0x00795584;

struct ImgObj { };
extern "C" ImgObj* g_0x00795928;
extern "C" ImgObj* g_0x00795a10;
extern "C" ImgObj* g_0x00795a14;
extern "C" ImgObj* g_0x007957a8;

#include "EQ_HSlider2.h"
void EQ_HSlider2::draw()   // 0x004984f5
{
    char buf[80];

    if (!IsActive()) // 0x0049cdab
        return;

    if (TrackHeld != 0) {
        int x = mouse_client_x_dinput_accum;   // 0x008092e8; MouseX
        int y = mouse_client_y_dinput_accum;   // 0x008092ec; MouseY
        g_pEQMain->NeedsRedraw = 1;
        LPRECT lprc = (LPRECT)DestRect;
        int oldLeft = DestRect[0];
        int oldTop = DestRect[1];
        DestRect[0] = x;
        DestRect[1] = y;
        if (0x200 < x) lprc->left = 0x200;
        if (lprc->left < 0) lprc->left = 0;
        if (0x1a0 < y) DestRect[1] = 0x1a0;
        if (DestRect[1] < 0) DestRect[1] = 0;
        x = lprc->left;
        y = DestRect[1];
        int deltaX = x - oldLeft;
        int deltaY = y - oldTop;
        SetRect(lprc, x, y, x + 0x80, y + 0x40); // 0x005e32b0
        for (EQ_Button* it = Buttons; it != 0; it = it->Next) {
            it->Move(deltaX, deltaY); // 0x0043fd1e
            CopyRect((LPRECT)ButtonRects[it->Id], (LPRECT)it->Rect); // 0x005e32ac
        }
    }

    SetRect(&g_0x00795584->rect_4, 0x158, 0xf2, 0x1d8, 0x132); // 0x005e32b0
    g_0x00795584->field_0 = g_pMain3->OverlayHandle;
    ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(ButtonRects[0]), 1);

    short s = PressedButton;
    if (s != -1) {
        switch (s) {
        case 1:
            ((EQ_Image*)(g_0x00795928))->draw((tagRECT*)(ButtonRects[1]), 1);
            break;
        case 2:
            ((EQ_Image*)(g_0x00795a10))->draw((tagRECT*)(ButtonRects[2]), 1);
            break;
        case 3:
            ((EQ_Image*)(g_0x00795a14))->draw((tagRECT*)(ButtonRects[3]), 1);
            break;
        }
    }
    ((EQ_Image*)(g_0x007957a8))->draw((tagRECT*)(ButtonRects[4]), 1);
    sprintf(buf, "%d", Position);  // 0x005c5f6c; 0x005fb348
    g_pTextO->WriteTextHD(buf, (short)ButtonRects[5][0], (short)ButtonRects[5][1], 7, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c
}
