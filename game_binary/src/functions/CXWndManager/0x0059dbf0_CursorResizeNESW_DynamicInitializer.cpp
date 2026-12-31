#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CTextureAnimation.h"   // the real default ctor ??0CTextureAnimation@@QAE@XZ (0x00595920)

// 0x0059dbf0 CursorResizeNESW_DynamicInitializer: constructs g_CursorResizeNESW (CTextureAnimation() 0x00595920)
extern "C" CTextureAnimation g_CursorResizeNESW;   // 0x00809e80; the northeast-southwest resize cursor (Mac's CXWndManager::sm_curResizeNESW)

extern "C" void __cdecl CursorResizeNESW_DynamicInitializer() {   // 0x0059dbf0
    (&g_CursorResizeNESW)->CTextureAnimation::CTextureAnimation();   // 0x00809e80; 0x00595920
}
