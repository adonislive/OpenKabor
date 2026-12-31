#include "Image.h"

// 0x1000a770 -- makes a whole surface half as bright
void __cdecl surface_darken(UISurface *surface)
{
    surface_darkenrect(surface, 0, 0, surface->width, surface->height);
}
