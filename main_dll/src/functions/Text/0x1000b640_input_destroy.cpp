#include "Text.h"

// 0x1000b640 -- takes an input field off its surface and frees it. What it showed stays on the screen
void __cdecl input_destroy(UIInputField *field)
{
    LinkedListNode *node;

    if (field != 0) {
        if (field == pressedElement)   // 0x1005e164
            pressedElement = 0;   // 0x1005e164
        if (focusedField == field)   // 0x1005e1bc
            focusedField = 0;   // 0x1005e1bc
        for (node = field->parent->children.first; node != 0; node = node->next) {
            if (field == node->data) {
                removeLinkedListNode(&field->parent->children, node);
                break;
            }
        }
        surface_release(field->surface);
        if (field->borrowedBackground == 0)
            surface_release(field->background);
        free(field->text);
        if (field->maskedText != 0)
            free(field->maskedText);
        free(field);
    }
}
