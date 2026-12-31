#include <string.h>
#include "UI.h"

// 0x10007b90 -- draws the background, then the rows from the first shown one on, with a bar under the chosen one; each text is cut off at its column's
// width. Background and bar always go to the screen, the texts to the list's surface: every list is on the screen
void __cdecl listbox_draw(UIScrollableList *list)
{
    LinkedListNode *node, *columnNode;
    UIListItem *item, *column;
    int i, x;
    RECT area;
    HDC dc;

    surface_blit(screenSurface, list->area.left, list->area.top, list->background, 0, 0,   // 0x1005e1b0
                 list->area.right - list->area.left, list->area.bottom - list->area.top, 0);
    area.left = list->area.left;
    area.top = list->area.top;
    area.right = list->area.left;
    area.bottom = list->area.top + ((list->flags & UILIST_SMALL_ROWS) ? 11 : 13);
    list->parent->surface->GetDC(&dc);
    SetBkMode(dc, TRANSPARENT);
    if (list->flags & UILIST_SMALL_ROWS)
        SelectObject(dc, smallFont);   // 0x1005e1c4
    else
        SelectObject(dc, normalFont);   // 0x1005e1c0
    node = list->items.first;
    for (i = 0; i < list->first; i++)
        node = node->next;
    for (; node != 0; node = node->next) {
        if (area.bottom > list->area.bottom)
            break;
        item = (UIListItem *)node->data;
        if (i == list->selected) {
            list->parent->surface->ReleaseDC(dc);
            for (x = area.left; x + list->highlight->width <= list->area.right; x += list->highlight->width)
                surface_blit(screenSurface, x, area.top, list->highlight, 0, 0, list->highlight->width, list->highlight->height, 0);   // 0x1005e1b0
            list->parent->surface->GetDC(&dc);
            SetBkMode(dc, TRANSPARENT);
            if (list->flags & UILIST_SMALL_ROWS)
                SelectObject(dc, smallFont);   // 0x1005e1c4
            else
                SelectObject(dc, normalFont);   // 0x1005e1c0
        }
        area.right += item->width;
        SetTextColor(dc, item->color);
        ExtTextOutW(dc, area.left + 2, area.top, ETO_CLIPPED, &area, item->text, wcslen(item->text), 0);
        area.left = area.right;
        for (columnNode = item->columns.first; columnNode != 0; columnNode = columnNode->next) {
            column = (UIListItem *)columnNode->data;
            SetTextColor(dc, column->color);
            area.right += column->width;
            ExtTextOutW(dc, area.left + 2, area.top, ETO_CLIPPED, &area, column->text, wcslen(column->text), 0);
            area.left = area.right;
        }
        area.left = list->area.left;
        area.right = list->area.left;
        area.top = area.bottom;
        area.bottom += (list->flags & UILIST_SMALL_ROWS) ? 11 : 13;
        i++;
    }
    if (list->flags & UILIST_SMALL_ROWS)
        SelectObject(dc, smallFont);   // 0x1005e1c4
    else
        SelectObject(dc, normalFont);   // 0x1005e1c0
    list->parent->surface->ReleaseDC(dc);
}
