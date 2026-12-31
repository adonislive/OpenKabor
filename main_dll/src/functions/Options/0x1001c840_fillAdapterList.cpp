#include "Options.h"
#include "TextStyles.h"

// 0x1001c840 -- puts the display adapters into the list of their dialog
void __cdecl fillAdapterList()
{
    int i;

    for (i = 0; i < adapterCount; i++)   // 0x1006796c
        listbox_add_row(adapterList, 0xe0, adapterDescriptions[i], 0, TEXTCOLOR_LIGHT_BROWN);   // 0x100676e4, 0x100678e8
    listbox_draw(adapterList);   // 0x100676e4
    adapterScrollbar->count = adapterList->items.count - adapterList->rows + 1;   // 0x100673e8, 0x100676e4
    adapterScrollbar->position = adapterList->first;   // 0x100673e8, 0x100676e4
    scrollbar_draw(adapterScrollbar);   // 0x100673e8
}