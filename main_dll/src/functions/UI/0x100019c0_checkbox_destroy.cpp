#include <stdlib.h>
#include "UI.h"

// 0x100019c0 checkbox_destroy (the DLL's own name, from its error text) -- takes a checkbox off its surface and frees it with its pictures.
// Mistake of the DLL: it doesn't clear elementUnderMouse, as button_destroy does. When the mouse is on the checkbox, the window
// procedure still uses the freed one at the mouse's next move
void __cdecl checkbox_destroy(UICheckbox *checkbox)
{
    LinkedListNode *node;

    if (checkbox == 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_CHECK_NULL]);   // 0x1007ff60
        return;
    }
    if (checkbox->images[0] != 0)
        surface_release(checkbox->images[0]);
    if (checkbox->images[1] != 0)
        surface_release(checkbox->images[1]);
    for (node = checkbox->parent->children.first; node != 0; node = node->next) {
        if (checkbox == node->data) {
            removeLinkedListNode(&checkbox->parent->children, node);
            break;
        }
    }
    free(checkbox);
}
