#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dDestroyPalette, t3dCreatePalette

// 0x004a3cb6 CDisplay_RecreatePalette
// Our code's name; no Mac, PPC or MMOBUGS name is tied to it. It destroys Palette and creates a new one from its two
// arguments. The file name and the label were t3dEnableAutoMipMapping__, the name of the t3d pointer 0x007f997c that
// InitDDraw 0x004a5171 calls just before it.

void CDisplay::RecreatePalette(int bmpWad, int fileName)   // 0x004a3cb6; both callers pass (BmpWad[0], "Palette.bmp")
{
    if (Palette != 0) {
        t3dDestroyPalette(World, Palette);   // 0x007f9958
    }
    Palette = 0;
    int new_p = t3dCreatePalette(World, bmpWad, fileName, 1);   // 0x007f98c8
    Palette = new_p;
    if (new_p == 0) {
        LastResult = 1;
    }
}
