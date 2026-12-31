#include <stdlib.h>
#include "UI.h"

// 0x10007ac0 -- takes the list off its surface and frees it with its rows. Mistake of the DLL: pressedElement can still point at it, and unless
// a button, list or rollout was pressed in between, 0x10006570 reads the freed list the next time the left button is let go
void __cdecl listbox_destroy(UIScrollableList *list)
{
    UIListItem *item, *column;
    LinkedListNode *node;

    surface_release(list->background);
    surface_release(list->highlight);
    while (list->items.first != 0) {
        item = (UIListItem *)removeLinkedListNode(&list->items, list->items.first);
        while (item->columns.first != 0) {
            column = (UIListItem *)removeLinkedListNode(&item->columns, item->columns.first);
            if (column->text != 0)
                free(column->text);
            free(column);
        }
        if (item->text != 0)
            free(item->text);
        free(item);
    }
    for (node = list->parent->children.first; node != 0; node = node->next) {
        if (list == node->data) {
            removeLinkedListNode(&list->parent->children, node);
            break;
        }
    }
    free(list);
}
