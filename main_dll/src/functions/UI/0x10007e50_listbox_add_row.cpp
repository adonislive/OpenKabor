#include <stdlib.h>
#include <string.h>
#include "UI.h"

// 0x10007e50 -- adds a row at the end, with a copy of the text; width is that of its first column, in pixels. Returns the row, or 0 when there is no
// memory. The list isn't drawn again
UIListItem * __cdecl listbox_add_row(UIScrollableList *list, int width, const wchar_t *text, int index, int color)
{
    UIListItem *item;

    item = (UIListItem *)malloc(sizeof(UIListItem));
    if (item != 0) {
        item->width = width;
        item->text = _wcsdup(text);
        item->index = index;
        item->field_0c = 0;
        item->color = color;
        initializeLinkedList(&item->columns);
        insertLinkedListNodeAfter(&list->items, 0, item);
    }
    return item;
}
