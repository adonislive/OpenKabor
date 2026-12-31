#include "UI.h"

// 0x10008060 -- scrolls the list to its end. Mistake of the DLL: it passes the number of rows, one more than the last row's number. With as many rows as
// fit, or more, that becomes the first one shown, and the list is drawn empty
void __cdecl listbox_scroll_to_end(UIScrollableList *list)
{
    LinkedListNode *node;
    int count;

    count = 0;
    for (node = list->items.first; node != 0; node = node->next)
        count++;
    listbox_scroll_to(list, count);
}
