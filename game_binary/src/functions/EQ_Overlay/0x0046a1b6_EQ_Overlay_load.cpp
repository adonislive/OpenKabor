
// 0x0046a1b6 EQ_Overlay_load

#include "EQ_Overlay.h"
#include "CDisplay.h"
void EQ_Overlay::load(int active, int overlayId) {   // 0x0046a1b6
    if(overlayId) {
        OwnsHandle = 0;
        OverlayHandle = overlayId;
    } else {
        OverlayHandle = g_pDisplay->LoadOverlay(ResourceFile, BitmapFile, active); // 0x004a9756
        OwnsHandle = 1;
    }
}
