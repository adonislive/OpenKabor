#include "UI.h"

// 0x100089a0 -- draws the scrollbar. While the thumb is dragged the position follows it; otherwise the thumb follows the position. Mistake of the DLL:
// for a list with fewer rows than fit, count is 0 or less, and a position of 0 becomes count - 1, below 0. Most dialogs make that 0 again; the chat's and
// the guilds' lists take it for their first row, and then a click on a row chooses one above it or none
void __cdecl scrollbar_draw(UIScrollbar *scrollbar)
{
    UISurface *image;
    RECT from;

    if (scrollbar != 0) {
        if (scrollbar->dragging) {
            if (scrollbar->thumbY < scrollbar->track.top)
                scrollbar->thumbY = scrollbar->track.top;
            else if (scrollbar->thumbY > scrollbar->track.bottom - scrollbar->thumb->height)
                scrollbar->thumbY = scrollbar->track.bottom - scrollbar->thumb->height;
            scrollbar->position = (scrollbar->thumbY - scrollbar->track.top) * (scrollbar->count - 1);
            scrollbar->position /= scrollbar->track.bottom - scrollbar->thumb->height - scrollbar->track.top;
        }
        if (scrollbar->position < 0)
            scrollbar->position = 0;
        else if (scrollbar->position >= scrollbar->count)
            scrollbar->position = scrollbar->count - 1;
        if (scrollbar->count > 1)
            scrollbar->thumbY = (scrollbar->track.bottom - scrollbar->thumb->height - scrollbar->track.top)
                                * scrollbar->position / (scrollbar->count - 1) + scrollbar->track.top;
        else
            scrollbar->thumbY = scrollbar->track.top;
        surface_blit(scrollbar->parent, scrollbar->area.left, scrollbar->area.top, scrollbar->background, 0, 0,
                     scrollbar->background->width, scrollbar->background->height, UIBLIT_TRANSPARENT);
        if (scrollbar->position == 0)
            image = scrollbar->up2;
        else
            image = scrollbar->up1;
        surface_blit(scrollbar->parent, scrollbar->up.left + 2, scrollbar->up.top, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);
        if (scrollbar->position >= scrollbar->count - 1)
            image = scrollbar->down2;
        else
            image = scrollbar->down1;
        surface_blit(scrollbar->parent, scrollbar->down.left + 2, scrollbar->down.top, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);
        if (scrollbar->thumbY > scrollbar->track.bottom - scrollbar->thumb->height)
            scrollbar->thumbY = scrollbar->track.bottom - scrollbar->thumb->height;
        from.left = 0;                           // the whole thumb. Its width and height passed directly compile to other code
        from.top = 0;
        from.bottom = scrollbar->thumb->height;
        from.right = scrollbar->thumb->width;
        surface_blit(scrollbar->parent, scrollbar->track.left + 2, scrollbar->thumbY, scrollbar->thumb,
                     from.left, from.top, from.right, from.bottom, UIBLIT_TRANSPARENT);
    }
}
