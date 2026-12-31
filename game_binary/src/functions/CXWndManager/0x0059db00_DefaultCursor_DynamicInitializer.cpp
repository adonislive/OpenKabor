#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CTextureAnimation.h"   // the real default ctor ??0CTextureAnimation@@QAE@XZ (0x00595920)

// 0x0059db00 DefaultCursor_DynamicInitializer: constructs g_DefaultCursor (CTextureAnimation() 0x00595920)
extern "C" CTextureAnimation g_DefaultCursor;   // 0x00809f70; the default cursor (Mac's CXWndManager::sm_curDefault)

extern "C" void __cdecl DefaultCursor_DynamicInitializer() {   // 0x0059db00
    (&g_DefaultCursor)->CTextureAnimation::CTextureAnimation();   // 0x00809f70; 0x00595920
}
