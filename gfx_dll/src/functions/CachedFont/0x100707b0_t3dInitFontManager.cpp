/* 0x100707b0 t3dInitFontManager: makes the font manager, which draws text from textures, for the Direct3D device there is now. The
   DLL's own mistake: when its Init 0x10073640 fails it is destroyed again, and the destructor 0x10073480 crashes, because it reads the table
   of fonts, which Init makes last. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"
#include "T3dglob.h"

extern "C" void t3dInitFontManager(void)
{
    g_pFontManager = new CFontManager(_t3dgGlobals.device.pD3DDevice8);   /* 0x10646550 */
    if (g_pFontManager && g_pFontManager->Init()) {   /* 0x10646550 */
        delete g_pFontManager;   /* 0x10646550 */
        g_pFontManager = 0;   /* 0x10646550 */
    }
}
