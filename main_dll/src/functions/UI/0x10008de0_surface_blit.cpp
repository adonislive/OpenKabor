#include "UI.h"

// 0x10008de0 surface_blit (the DLL's own name, from its error text) -- copies a part of one surface to another; flags: the UIBLIT_ words. Returns false
// without a surface; when DirectDraw refuses, the program ends
bool __cdecl surface_blit(UISurface *to, int toX, int toY, UISurface *from, int fromX, int fromY, int width, int height, int flags)
{
    RECT area;
    HRESULT result;
    int transfer;

    if (to == 0)
        return false;
    if (from == 0)
        return false;
    area.left = fromX;
    area.top = fromY;
    area.right = fromX + width;
    area.bottom = fromY + height;
    transfer = DDBLTFAST_WAIT;                   // the DLL tests each flag twice; with else the code is shorter
    if (flags & UIBLIT_TRANSPARENT)
        transfer |= DDBLTFAST_SRCCOLORKEY;
    if (!(flags & UIBLIT_TRANSPARENT))
        transfer |= DDBLTFAST_NOCOLORKEY;
    if (flags & UIBLIT_ONTO_KEY)
        transfer |= DDBLTFAST_DESTCOLORKEY;
    if (!(flags & UIBLIT_ONTO_KEY))
        transfer |= DDBLTFAST_NOCOLORKEY;
    result = to->surface->BltFast(toX, toY, from->surface, &area, transfer);
    if (result != 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_SURFACE_BLIT_FAILED], result, toX, toY, area.left, area.top, area.right, area.bottom);   // 0x1007ff60
        return false;
    }
    return true;
}
