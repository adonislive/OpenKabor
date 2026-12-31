#include <string.h>  // strcpy (the real C runtime header)
// 0x0043bdc5 EQ_3DView_EQ_3DView
// __EH_prolog based constructor

extern "C" unsigned char g_0x008092d8;

#include "EQ_Overlay.h"

#include "EQ_3DView.h"
#include "EQMisc.h"   // g_bNewUI

// 0x0043bdc5 EQ_3DView_EQ_3DView
EQ_3DView::EQ_3DView()
{
    // (the compiler's vptr store, ??_7EQ_3DView 0x005e7688)
    BlinkToggle = 0;
    int* p = BuffActive;
    for (int i = 0; i < 16; i++) p[i] = 0;
    AirBarWidth |= (short)0xFFFF;    // = -1, written as |= (eqgame's or word ptr, 0xffff)
    CastBarWidth |= (short)0xFFFF;
    Active = 1;
    Buttons = 0;
    Unknown0C8 = 0;
    IgnoreBounds = 0;
    Unknown0E0 = 0;
    Unknown464 = 0;
    NeedsFullRedraw = 0;
    UpdateRects(); // 0x0043bec9
    strcpy(ResourceFile, "Overlays.t3d");  // 0x005c63c0; 0x005fea70
    strcpy(BitmapFile, "palette.bmp");  // 0x005c63c0; 0x005fea64
    if (!g_bNewUI) {
        load(0, 0);
    }
}
