#include "EQ_Main16.h"
// 0x004cc77e EQ_Columns_drawFrame
// Mac (__ZN10EQ_Columns9drawFrameEP7tagRECT) and PPC name it; ours was DrawColumnBorders. It draws the four edges of a frame
// around the given rect. Caller: drawBorders 0x004cc923. It takes tagRECT*, as Mac and PPC declare it (ours took void*).
// member function -- ECX = this, RET 4 (1 stack param columnRect)

#include "EQ_Overlay.h"
struct tagRECT { int left, top, right, bottom; };

extern "C" __declspec(dllimport) int __stdcall SetRect(void* rect, int l, int t, int r, int b);


#include "EQ_Columns.h"
#include "EQMisc.h"   // g_ScreenMode
void EQ_Columns::drawFrame(tagRECT* columnRect)   // 0x004cc77e
{
    tagRECT sourceRect;
    tagRECT destRect;
    int borderWidth;
    int yBottom;

    yBottom = columnRect->bottom - columnRect->top;
    borderWidth = (columnRect->right - columnRect->left) + 1 + (int)((char*)&borderWidth - (char*)&borderWidth);

    SetRect(&sourceRect, 0, 0, borderWidth, 1);
    if (g_ScreenMode == 2 && g_viewport_right != 0x280)
        drawExplicit(g_pMain16->OverlayHandle, (int)(&sourceRect), (int*)(columnRect)); // 0x0046a109
    else
        drawPartial(g_pMain16->OverlayHandle, (int)(&sourceRect), (int)(columnRect), 1); // 0x0046a173

    SetRect(&sourceRect, 0x27f, 0, 0x280, yBottom);
    if (g_ScreenMode == 2 && g_viewport_right != 0x280)
        drawExplicit(g_pMain16->OverlayHandle, (int)(&sourceRect), (int*)(columnRect)); // 0x0046a109
    else
        drawPartial(g_pMain16->OverlayHandle, (int)(&sourceRect), (int)(columnRect), 1); // 0x0046a173

    SetRect(&sourceRect, 0, 0, borderWidth, 1);
    SetRect(&destRect, columnRect->left, columnRect->bottom, 2000, 2000);
    if (g_ScreenMode == 2 && g_viewport_right != 0x280)
        drawExplicit(g_pMain16->OverlayHandle, (int)(&sourceRect), (int*)(&destRect)); // 0x0046a109
    else
        drawPartial(g_pMain16->OverlayHandle, (int)(&sourceRect), (int)(&destRect), 1); // 0x0046a173

    SetRect(&sourceRect, 0x27f, 0, 0x280, yBottom);
    SetRect(&destRect, columnRect->right, columnRect->top, 2000, 2000);
    if (g_ScreenMode == 2 && g_viewport_right != 0x280)
        drawExplicit(g_pMain16->OverlayHandle, (int)(&sourceRect), (int*)(&destRect)); // 0x0046a109
    else
        drawPartial(g_pMain16->OverlayHandle, (int)(&sourceRect), (int)(&destRect), 1); // 0x0046a173
}
