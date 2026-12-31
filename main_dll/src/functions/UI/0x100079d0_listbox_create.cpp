#include <stdlib.h>
#include "UI.h"

// 0x100079d0 -- makes a list without rows. What the screen shows at its place becomes the background. A row is 13 pixels high, 11 with UILIST_SMALL_ROWS.
// Returns 0 when there is no memory
UIScrollableList * __cdecl listbox_create(UISurface *parent, int x, int y, int width, int height, int flags, int color)
{
    UIScrollableList *list;

    list = (UIScrollableList *)malloc(sizeof(UIScrollableList));
    if (list != 0) {
        list->type = UIELEMENT_LIST;
        list->parent = parent;
        list->area.left = x;
        list->area.top = y;
        list->area.right = x + width;
        list->area.bottom = y + height;
        initializeLinkedList(&list->items);
        list->flags = flags;
        list->first = 0;
        list->rows = (list->area.bottom - list->area.top) / ((flags & UILIST_SMALL_ROWS) ? 11 : 13);
        list->selected = -1;
        list->onClick = 0;
        list->color = color;
        list->background = surface_create(width, height, 0x10);
        surface_blit(list->background, 0, 0, screenSurface, x, y, width, height, 0);   // 0x1005e1b0
        list->highlight = surface_load_cached(L"highlight.bmp", 0x10);
        insertLinkedListNodeAfter(&parent->children, 0, list);
    }
    return list;
}
