#include "UI.h"

// 0x10008000 -- the chosen row's number, counted from 0; -1 for none, and when the list has no row with that number
int __cdecl listbox_get_selected_index(UIScrollableList *list)
{
    LinkedListNode *node;
    int i;

    if (list->selected >= 0) {
        i = 0;
        for (node = list->items.first; node != 0; node = node->next) {
            if (list->selected == i)
                return i;
            i++;
        }
    }
    return -1;
}
