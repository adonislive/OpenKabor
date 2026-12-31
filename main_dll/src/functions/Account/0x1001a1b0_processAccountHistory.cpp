#include "Account.h"

// 0x1001a1b0 -- puts the server's answer to 0x10031370 into the account's history: three texts for each line. A fourth is read but not shown.
// Mistakes of the DLL: 0x10008060 scrolls one row too far, so with 25 rows or more the list stays empty until the scrollbar is used; and a server's text
// of 0x200 characters or more runs over its room
void __cdecl processAccountHistory(char *message)
{
    wchar_t secondColumn[0x200];
    wchar_t thirdColumn[0x200];
    wchar_t firstColumn[0x200];
    wchar_t notShown[0x200];
    unsigned int i;
    UIListItem *item;

    unpack_begin(message);
    g_0x1005e7d0 = unpack_long();
    historyFirst = unpack_long();   // 0x1005e7cc
    historyCount = unpack_long();   // 0x1005e7d4
    for (i = 0; i < historyCount; i++) {   // 0x1005e7d4
        wcscpy(firstColumn, IncommingConvert(unpack_string()));
        wcscpy(notShown, IncommingConvert(unpack_string()));
        wcscpy(secondColumn, IncommingConvert(unpack_string()));
        wcscpy(thirdColumn, IncommingConvert(unpack_string()));
        item = listbox_add_row(historyList, 0xaa, firstColumn, 0, TEXTCOLOR_LIGHT_BROWN);   // 0x1005e2b8
        listbox_add_column(historyList, item, 0x118, secondColumn, TEXTCOLOR_LIGHT_BROWN);   // 0x1005e2b8
        listbox_add_column(historyList, item, 0x118, thirdColumn, TEXTCOLOR_LIGHT_BROWN);   // 0x1005e2b8
        listbox_add_row(historyList, 0x96, L" ", 0, TEXTCOLOR_DARK_BROWN);   // 0x1005e2b8
    }
    listbox_scroll_to_end(historyList);   // 0x1005e2b8
    historyScrollbar->count = historyList->items.count - historyList->rows + 1;   // 0x1005e25c, 0x1005e2b8
    historyScrollbar->position = historyList->first;   // 0x1005e25c, 0x1005e2b8
    scrollbar_draw(historyScrollbar);   // 0x1005e25c
}
