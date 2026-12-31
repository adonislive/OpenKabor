#include "UI.h"

// 0x10008030 -- draws the list with this row in sight: when it isn't, it becomes the first one shown. A number below 0 moves nothing
void __cdecl listbox_scroll_to(UIScrollableList *list, int index)
{
    if (index >= 0) {
        if (index < list->first)
            list->first = index;
        else if (index > list->first + list->rows - 1)
            list->first = index;                 // the same line again: one test for both compiles to other code
    }
    listbox_draw(list);
}
