#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dOverlayDestroy

// 0x004a973d CDisplay_CloseOverlay

// 0x004a973d
void CDisplay::CloseOverlay(int overlayHandle) {
    if (overlayHandle)
        t3dOverlayDestroy(World, overlayHandle);   // 0x007f9a8c
}
