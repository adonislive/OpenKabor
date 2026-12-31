#include "UI.h"

// 0x10007f10 -- the row with this number, counted from 0; 0 when there is none
UIListItem * __cdecl listbox_get_row(UIScrollableList *list, int index)
{
    LinkedListNode *node;
    int i;

    i = 0;
    for (node = list->items.first; node != 0; node = node->next) {
        if (index == i)
            return (UIListItem *)node->data;
        i++;
    }
    return 0;
}
