#include "Account.h"
#include "Language.h"

// 0x10014b40 -- a checkbox for each choice of entry, step apart and rowHeight below when the row is full; checked has a bit for each checkbox
void __cdecl createCheckboxGroup(UICheckbox **checkboxes, int x, int y, RegisterEntry *entry, int step, int rowHeight, int checked)
{
    int bit;
    int font;
    int boxX;
    int i;

    boxX = x;
    bit = 1;
    font = getConfigFileReader(true, "eqfecfg.cfg")->language == LANGUAGE_KOREAN ? 0xc : 0xe;
    for (i = 0; i < entry->size; i++) {
        checkboxes[i] = checkbox_create(screenSurface, boxX, y, L"chekbox1.bmp", L"chekbox2.bmp", bit & checked, TEXTCOLOR_DARK_BROWN,   // 0x1005e1b0
                                        entry->getItemByIndex(i), font, 0);
        boxX += step;
        bit += bit;
        if (boxX + step > 0x280) {
            y += rowHeight;
            boxX = x;
        }
    }
}
