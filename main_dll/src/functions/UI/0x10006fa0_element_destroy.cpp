#include "UI.h"

// 0x10006fa0 -- destroys an element of any kind
void __cdecl element_destroy(void *element)
{
    if (element != 0) {
        switch (((UIElement *)element)->type) {
        case UIELEMENT_BUTTON:
            button_destroy((UIButton *)element);
            break;
        case UIELEMENT_CHECKBOX:
            checkbox_destroy((UICheckbox *)element);
            break;
        case UIELEMENT_ROLLOUT:
            rollout_destroy((UIRollout *)element);
            break;
        case UIELEMENT_INPUT:
        case UIELEMENT_INPUT_LINES:
        case UIELEMENT_INPUT_READONLY:
            input_destroy((UIInputField *)element);
            break;
        case UIELEMENT_LIST:
            listbox_destroy((UIScrollableList *)element);
            break;
        case UIELEMENT_SCROLLBAR:
            scrollbar_destroy((UIScrollbar *)element);
            break;
        }
    }
}
