/* 0x1006bc30 t3dClearDeferred2DItems: forgets everything that was noted to be drawn in front of the 3D view, and frees the copies of the texts. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dClearDeferred2DItems(void)
{
    int i;

    _t3dClearDeferred2DPrims();
    for (i = 0; i < s_iNumDeferredText; i++) {
        if (s_aDeferredText[i].text) {
            t3dFreeMemory(s_aDeferredText[i].text);
            s_aDeferredText[i].text = NULL;
        }
    }
    s_iNumDeferredText = 0;
    g_iNumDeferredOverlays = 0;
    _t3dClearDeferredCachedNameTagText();
    _t3dClearDeferredCachedText();
    _t3dSetDiscard();
    g_iNumDeferred2DItems = 0;
}
