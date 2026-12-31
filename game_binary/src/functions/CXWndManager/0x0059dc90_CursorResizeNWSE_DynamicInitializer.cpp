#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CTextureAnimation.h"   // the real default ctor ??0CTextureAnimation@@QAE@XZ (0x00595920)

// 0x0059dc90 CursorResizeNWSE_DynamicInitializer: constructs g_CursorResizeNWSE (CTextureAnimation() 0x00595920)
extern "C" CTextureAnimation g_CursorResizeNWSE;   // 0x00809de0; the north-west / south-east resize cursor (Mac's CXWndManager::sm_curResizeNWSE)

extern "C" void __cdecl CursorResizeNWSE_DynamicInitializer() {   // 0x0059dc90
    (&g_CursorResizeNWSE)->CTextureAnimation::CTextureAnimation();   // 0x00809de0; 0x00595920
}
