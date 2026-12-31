#include "UI.h"

// 0x10007f40 -- takes all rows out of the list and frees them. The number of the chosen row stays, and the list isn't drawn again
void __cdecl listbox_clear(UIScrollableList *list)
{
    LinkedListNode *node, *next;

    for (node = list->items.first; node != 0; node = next) {
        next = node->next;
        listbox_remove_row(list, (UIListItem *)node->data);
    }
}
