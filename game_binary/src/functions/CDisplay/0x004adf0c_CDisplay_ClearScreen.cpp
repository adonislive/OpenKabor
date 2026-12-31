#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dUpdateDisplay, t3dClearRenderToBlack

// 0x004adf0c CDisplay_ClearScreen

// 0x004adf0c
void CDisplay::ClearScreen() {
    void (__cdecl *update)(int) = t3dClearRenderToBlack;   // 0x007f98ac
    update(0);
    t3dUpdateDisplay(RenderContext);   // 0x007f9bc8
    update(0);
}
