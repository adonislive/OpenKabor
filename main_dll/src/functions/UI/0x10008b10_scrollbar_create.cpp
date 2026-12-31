#include <stdlib.h>
#include "UI.h"

// 0x10008b10 -- makes a scrollbar and draws it; the caller sets count and position afterwards. Without a background it keeps a picture of what the
// surface shows there. Returns 0 when there is no surface or no memory
UIScrollbar * __cdecl scrollbar_create(UISurface *parent, int x, int y, int width, int height, UISurface *background)
{
    UIScrollbar *scrollbar;
    RECT to;
    DDBLTFX effects;

    if (parent == 0)
        return 0;
    scrollbar = (UIScrollbar *)malloc(sizeof(UIScrollbar));
    if (scrollbar != 0) {
        scrollbar->type = UIELEMENT_SCROLLBAR;
        scrollbar->parent = parent;
        scrollbar->area.left = x;
        scrollbar->area.top = y;
        scrollbar->area.right = x + width;
        scrollbar->area.bottom = y + height;
        if (background != 0)
            scrollbar->background = background;
        else {
            scrollbar->background = surface_create(width, height, 0x10);
            to.left = 0;
            to.top = 0;
            to.right = width;
            to.bottom = height;
            effects.dwSize = sizeof(effects);
            effects.dwROP = SRCCOPY;
            scrollbar->background->surface->Blt(&to, parent->surface, &scrollbar->area, DDBLT_WAIT | DDBLT_ROP, &effects);
        }
        scrollbar->up1 = surface_load_cached(L"sbup1.bmp", 0x10);
        scrollbar->up2 = surface_load_cached(L"sbup2.bmp", 0x10);
        scrollbar->down1 = surface_load_cached(L"sbdown1.bmp", 0x10);
        scrollbar->down2 = surface_load_cached(L"sbdown2.bmp", 0x10);
        scrollbar->thumb = surface_load_cached(L"sbthumb.bmp", 0x10);
        scrollbar->up.left = scrollbar->area.left;
        scrollbar->up.top = scrollbar->area.top;
        scrollbar->up.right = scrollbar->up.left + scrollbar->up1->width;
        scrollbar->up.bottom = scrollbar->up.top + scrollbar->up1->height;
        scrollbar->down.left = scrollbar->area.left;
        scrollbar->down.bottom = scrollbar->area.bottom;
        scrollbar->down.right = scrollbar->down.left + scrollbar->down1->width;
        scrollbar->down.top = scrollbar->down.bottom - scrollbar->down1->height;
        scrollbar->track.left = scrollbar->area.left;
        scrollbar->track.top = scrollbar->up.bottom;
        scrollbar->track.right = scrollbar->area.right;
        scrollbar->track.bottom = scrollbar->down.top;
        scrollbar->count = 0;
        scrollbar->position = 0;
        scrollbar->dragging = false;
        scrollbar->thumbY = scrollbar->track.top;
        scrollbar_draw(scrollbar);
        insertLinkedListNodeAfter(&parent->children, 0, scrollbar);
    }
    return scrollbar;
}
