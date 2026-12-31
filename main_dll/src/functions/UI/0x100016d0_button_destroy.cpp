#include <stdlib.h>
#include "UI.h"

// 0x100016d0 button_destroy (the DLL's own name, from its error text) -- takes a button off its surface and frees it with its pictures. What
// is drawn stays
void __cdecl button_destroy(UIButton *button)
{
    LinkedListNode *node;

    if (button == 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_BUTTON_NULL]);   // 0x1007ff60
        return;
    }
    if (hotButton == button)   // 0x1005e03c
        hotButton = 0;   // 0x1005e03c
    if (button == pressedElement)   // 0x1005e164
        pressedElement = 0;   // 0x1005e164
    if (button == elementUnderMouse)   // 0x1005e168
        elementUnderMouse = 0;   // 0x1005e168
    if (button->images[0] != 0)
        surface_release(button->images[0]);
    if (button->images[1] != 0)
        surface_release(button->images[1]);
    if (button->images[2] != 0)
        surface_release(button->images[2]);
    for (node = button->parent->children.first; node != 0; node = node->next) {
        if (button == node->data) {
            removeLinkedListNode(&button->parent->children, node);
            break;
        }
    }
    free(button);
}
