#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CTextureAnimation.h"   // the real default ctor ??0CTextureAnimation@@QAE@XZ (0x00595920)

// 0x0059db50 CursorDrag_DynamicInitializer: constructs g_CursorDrag (CTextureAnimation() 0x00595920)
extern "C" CTextureAnimation g_CursorDrag;   // 0x00809f20; the drag cursor (Mac's CXWndManager::sm_curDrag)

extern "C" void __cdecl CursorDrag_DynamicInitializer() {   // 0x0059db50
    (&g_CursorDrag)->CTextureAnimation::CTextureAnimation();   // 0x00809f20; 0x00595920
}
