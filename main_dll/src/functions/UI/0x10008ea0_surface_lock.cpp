#include "UI.h"

// 0x10008ea0 surface_lock (the DLL's own name, from its error text) -- locks the surface, so that its pixels can be read and written: sets pixels and
// pitch, which are valid until surface_unlock. Returns false without a surface; when DirectDraw refuses, the program ends
bool __cdecl surface_lock(UISurface *surface)
{
    DDSURFACEDESC description;

    if (surface == 0)
        return false;
    ZeroMemory(&description, sizeof(description));
    description.dwSize = sizeof(description);
    surface->surface->Restore();
    if (surface->surface->Lock(0, &description, DDLOCK_WAIT, 0) != 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_LOCK_BLIT_FAILED]);   // 0x1007ff60
        return false;
    }
    surface->pixels = description.lpSurface;
    surface->pitch = description.lPitch;
    return true;
}
