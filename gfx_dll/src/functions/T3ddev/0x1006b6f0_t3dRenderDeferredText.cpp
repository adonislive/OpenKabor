/* 0x1006b6f0 _t3dRenderDeferredText: draws one of the texts that wait, once more when the font had to be made ready again, and frees its copy of the
   text. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "d3dfont.h"

extern "C" void _t3dRenderDeferredText(int index)
{
    if (index >= 0 && index < 800) {
        if (s_aDeferredText[index].text && s_aDeferredText[index].length > 0) {
            if (s_aDeferredText[index].font && s_aDeferredText[index].font->d3dFont) {
                if (s_aDeferredText[index].font->d3dFont->DrawText(s_aDeferredText[index].point.x, s_aDeferredText[index].point.y,
                        s_aDeferredText[index].color, (WCHAR*)s_aDeferredText[index].text, s_aDeferredText[index].flags) < 0) {
                    s_aDeferredText[index].font->d3dFont->RestoreDeviceObjects();
                    s_aDeferredText[index].font->d3dFont->DrawText(s_aDeferredText[index].point.x, s_aDeferredText[index].point.y,
                        s_aDeferredText[index].color, (WCHAR*)s_aDeferredText[index].text, s_aDeferredText[index].flags);
                }
            }
            t3dFreeMemory(s_aDeferredText[index].text);
            s_aDeferredText[index].text = NULL;
        }
    }
}
