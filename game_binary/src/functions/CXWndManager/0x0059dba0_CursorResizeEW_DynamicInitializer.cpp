#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CTextureAnimation.h"   // the real default ctor ??0CTextureAnimation@@QAE@XZ (0x00595920)

// 0x0059dba0 CursorResizeEW_DynamicInitializer: constructs g_CursorResizeEW (CTextureAnimation() 0x00595920)
extern "C" CTextureAnimation g_CursorResizeEW;   // 0x00809ed0; the east-west resize cursor (Mac's CXWndManager::sm_curResizeEW)

extern "C" void __cdecl CursorResizeEW_DynamicInitializer() {   // 0x0059dba0
    (&g_CursorResizeEW)->CTextureAnimation::CTextureAnimation();   // 0x00809ed0; 0x00595920
}
