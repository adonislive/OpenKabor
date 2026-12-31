#include "UI.h"

// 0x10001ab0 -- for a group of checkboxes of which one is always on: turns the clicked one on and the others off. Returns its number in the
// group; -1 when it was on already or isn't in the group
short __cdecl checkbox_select(UICheckbox *clicked, UICheckbox **group, short count, UICheckbox **selected)
{
    short i, j;

    if (clicked == *selected) {
        (*selected)->checked = 1;
        element_draw(*selected);
        return -1;
    }
    for (i = 0; i < count; i++) {
        if (clicked == group[i]) {
            *selected = clicked;
            for (j = 0; j < count; j++)
                group[j]->checked = 0;
            (*selected)->checked = 1;
            for (j = 0; j < count; j++)
                element_draw(group[j]);
            return i;
        }
    }
    return -1;
}
