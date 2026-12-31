#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CTextureAnimation.h"   // the real default ctor ??0CTextureAnimation@@QAE@XZ (0x00595920)

// 0x0059dc40 CursorResizeNS_DynamicInitializer: constructs g_CursorResizeNS (CTextureAnimation() 0x00595920)
extern "C" CTextureAnimation g_CursorResizeNS;   // 0x00809e30; the north-south resize cursor (Mac's CXWndManager::sm_curResizeNS)

extern "C" void __cdecl CursorResizeNS_DynamicInitializer() {   // 0x0059dc40
    (&g_CursorResizeNS)->CTextureAnimation::CTextureAnimation();   // 0x00809e30; 0x00595920
}
