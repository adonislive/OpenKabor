#include <stdlib.h>
#include "UI.h"

// 0x10007f70 -- takes one row out of the list and frees it. When it was the first row shown or one above it, the list begins one row earlier.
// Mistake of the DLL: the row's further columns stay in memory; no list that has them is emptied this way
void __cdecl listbox_remove_row(UIScrollableList *list, UIListItem *item)
{
    LinkedListNode *node;
    int i;

    i = 0;
    for (node = list->items.first; node != 0; node = node->next) {
        if (item == node->data) {
            removeLinkedListNode(&list->items, node);
            free(item->text);
            free(item);
            if (list->first > 0 && list->first >= i)
                list->first--;
            break;
        }
        i++;
    }
}
