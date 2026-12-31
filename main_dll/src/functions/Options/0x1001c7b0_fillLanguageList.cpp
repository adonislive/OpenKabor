#include "Options.h"
#include "TextStyles.h"

// 0x1001c7b0 -- puts the languages whose files are there into the list of the language dialog
void __cdecl fillLanguageList()
{
    int i;

    for (i = 0; i < LANGUAGE_COUNT; i++) {
        if (isLanguageAvailable(GetLanguageFromNumber(i)))
            listbox_add_row(languageList, 0xe0, languageNames[i], 0, TEXTCOLOR_LIGHT_BROWN);   // 0x10067628, 0x10067614
    }
    listbox_draw(languageList);   // 0x10067628
    languageScrollbar->count = languageList->items.count - languageList->rows + 1;   // 0x100633e4, 0x10067628
    languageScrollbar->position = languageList->first;   // 0x100633e4, 0x10067628
    scrollbar_draw(languageScrollbar);   // 0x100633e4
}