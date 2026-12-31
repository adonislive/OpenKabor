#include "UI.h"

// 0x10007fd0 -- the chosen row, 0 for none
UIListItem * __cdecl listbox_get_selected_row(UIScrollableList *list)
{
    LinkedListNode *node;
    int i;

    if (list->selected >= 0) {
        i = 0;
        for (node = list->items.first; node != 0; node = node->next) {
            if (list->selected == i)
                return (UIListItem *)node->data;
            i++;
        }
    }
    return 0;
}
