
// 0x0046be33 EQ_Overlay_LoadOverlayIfUsingOldUI
extern "C" unsigned char g_0x008092d8;

#include "EQ_Overlay.h"
#include "EQMisc.h"   // g_bNewUI
void EQ_Overlay::LoadOverlayIfUsingOldUI(int, int)   // 0x0046be33
{
    if (!g_bNewUI)
        load(1, 0);
}
