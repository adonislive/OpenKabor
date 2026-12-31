#include "UI.h"

// 0x10008f20 -- ends what surface_lock began: pixels and pitch are no longer valid
void __cdecl surface_unlock(UISurface *surface)
{
    surface->surface->Unlock(0);
}
