/* 0x1006af50 t3dCreateFont: makes a font: one of Windows, for texts on overlays (bGDI), or one drawn from a texture, for texts on the screen. Gives
   it, or NULL when 32 have been made since the start.
   The DLL's own mistakes: the font keeps 200 places for its name, which is not tested; and those given up count too. eqgame makes six
   each time the player goes from the server list into the game, so from the sixth time in one run on some are missing, and texts in them
   are not drawn. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "d3dfont.h"

extern "C" T3D_FONT* t3dCreateFont(const char* name, int height, DWORD flags, int bGDI)
{
    T3D_FONT* font = NULL;

    if (iNumActiveFonts < 32) {
        font = (T3D_FONT*)t3dAllocateMemory(sizeof(T3D_FONT));
        if (font) {
            strcpy(font->name, name);
            font->d3dFont = NULL;
            font->height = height;
            font->flags = flags;
            font->bGDI = bGDI;
            if (font->bGDI) {
                font->hFont = CreateFontA(height, 0, 0, 0, 0, 0, 0, 0, DEFAULT_CHARSET, 0, 0, NONANTIALIASED_QUALITY, VARIABLE_PITCH, name);
            } else {
                font->d3dFont = new CD3DFont((const WCHAR*)font->name, font->height, font->flags);
                font->d3dFont->InitDeviceObjects(_t3dgGlobals.device.pD3DDevice8);
                font->d3dFont->RestoreDeviceObjects();
            }
            paActiveFonts[iNumActiveFonts] = font;
            iNumActiveFonts++;
        }
    }
    return font;
}
