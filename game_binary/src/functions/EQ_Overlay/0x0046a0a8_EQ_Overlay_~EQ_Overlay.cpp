
// 0x0046a0a8 EQ_Overlay_~EQ_Overlay
#include "EQ_Overlay.h"
#include "CDisplay.h"
EQ_Overlay::~EQ_Overlay()   // 0x0046a0a8
{ DelButtons();
    if(OwnsHandle) g_pDisplay->CloseOverlay((int)((int*)OverlayHandle)); } // 0x004a973d
