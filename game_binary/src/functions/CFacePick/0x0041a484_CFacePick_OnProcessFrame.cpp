#include "EQPlayer.h"
#include "CFacePick.h"


#include "CXWnd.h"


// 0x0041a484 CFacePick_OnProcessFrame
// 0x0041a484 (was the stand-in CFacePick_l::g_0x0041a484 -- the real virtual, so the vtable slot reaches it)
int CFacePick::OnProcessFrame()
{
    if (g_pSelf && Race != (short)g_pSelf->Race) {
        Init(); // 0x0041a1bf
    }
    return CXWnd::OnProcessFrame();   // 0x00573490 (direct call to the base version)
}
