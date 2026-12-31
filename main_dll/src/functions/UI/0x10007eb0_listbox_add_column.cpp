#include <stdlib.h>
#include <string.h>
#include "UI.h"

// 0x10007eb0 -- adds one more column to a row, with a copy of the text; width in pixels. Returns the column, or 0 when there is no memory. list isn't
// used
UIListItem * __cdecl listbox_add_column(UIScrollableList *list, UIListItem *item, int width, const wchar_t *text, int color)
{
    UIListItem *column;

    column = (UIListItem *)malloc(sizeof(UIListItem));
    if (column != 0) {
        column->width = width;
        column->text = _wcsdup(text);
        column->index = item->columns.count;
        column->field_0c = 0;
        column->color = color;
        initializeLinkedList(&column->columns);
        insertLinkedListNodeAfter(&item->columns, 0, column);
    }
    return column;
}
