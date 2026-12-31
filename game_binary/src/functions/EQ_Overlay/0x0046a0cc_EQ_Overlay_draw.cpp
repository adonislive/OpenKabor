// 0x0046a0cc EQ_Overlay_draw


#include "EQ_Button.h"
#include "EQ_Overlay.h"
#include "CDisplay.h"
void EQ_Overlay::draw(int param) {   // 0x0046a0cc
    if(!IsActive()) return;
    g_pDisplay->DrawOverlay(OverlayHandle, (tagRECT*)(SourceRect), (tagPOINT*)(DestRect), param); // 0x004a9b9b
    EQ_Button* btn = Buttons;
    while(btn) {
        btn->draw(); // 0x0043fd44
        btn = btn->Next;
    }
}
