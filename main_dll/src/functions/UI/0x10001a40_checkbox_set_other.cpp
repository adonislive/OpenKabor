#include "UI.h"

// 0x10001a40 -- for two checkboxes of which one is always on: after a click on one it sets the other. The clicked one has changed already, in the window
// procedure. When clicked isn't the first one, it counts as the second
void __cdecl checkbox_set_other(UICheckbox *first, UICheckbox *second, UICheckbox *clicked)
{
    if (clicked == first) {
        if (first->checked == 1)
            second->checked = 0;
        else
            second->checked = 1;
        element_draw(second);
    }
    else {
        if (second->checked == 1)
            first->checked = 0;
        else
            first->checked = 1;
        element_draw(first);
    }
}
