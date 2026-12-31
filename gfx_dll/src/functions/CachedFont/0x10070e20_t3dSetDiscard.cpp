/* 0x10070e20 _t3dSetDiscard: the next text is written at the front of the vertex buffer again, and what is in it is thrown away. Called
   when the waiting texts are forgotten (t3dClearDeferred2DItems 0x1006bc30). */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void _t3dSetDiscard(void)
{
    if (g_pFontManager)   /* 0x10646550 */
        g_pFontManager->SetDiscard(true);   /* 0x10646550 */
}
