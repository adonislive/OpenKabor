#include "UI.h"

// 0x10008d50 surface_fillcolor (the DLL's own name, from its error text) -- fills the whole surface with one color. Returns false without a surface; when
// DirectDraw refuses, the program ends
bool __cdecl surface_fillcolor(UISurface *surface, COLORREF color)
{
    DDBLTFX effects;
    HRESULT result;

    effects.dwSize = sizeof(effects);
    effects.dwFillColor = convertRGBToPixelFormat(GetRValue(color), GetGValue(color), GetBValue(color));
    if (surface == 0)
        return false;
    result = surface->surface->Blt(0, 0, 0, DDBLT_WAIT | DDBLT_COLORFILL, &effects);
    if (result != 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_FILL_BLIT_FAILED], result, color);   // 0x1007ff60
        return false;
    }
    return true;
}
