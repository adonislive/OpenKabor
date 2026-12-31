// 0x0046a173 EQ_Overlay_drawPartial
// Mac (__ZN10EQ_Overlay11drawPartialEP14T3D_tagOVERLAYP7tagRECTS3_i) and PPC
// (drawPartial__10EQ_OverlayFP14T3D_tagOVERLAYP7tagRECTP7tagRECTi) name it as our code does; the label said
// EQ_Main_drawPartial, another class.
#include "EQ_Overlay.h"
#include "CDisplay.h"
void EQ_Overlay::drawPartial(int a, int b, int c, int d)   // 0x0046a173
{
    if(IsActive()) { // 0x0049cdab
        g_pDisplay->DrawOverlay(a, (tagRECT*)(b), (tagPOINT*)(c), d); // 0x004a9b9b
    }
}
