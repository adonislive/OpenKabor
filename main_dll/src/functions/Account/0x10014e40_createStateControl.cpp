#include "Account.h"

// 0x10014e40 -- shows the control for the state or province that fits the country, with text in it: Canada's or the USA's rollout, which opens rows
// lines high (Canada's always 13), or an input field for any other country
void __cdecl createStateControl(int rows, int x, int y, const wchar_t *text)
{
    wchar_t *copy;

    surface_blit(screenSurface, stateX, stateY, stateBackground, 0, 0, 0x14a, 0x12, 0);   // 0x1005e1b0, 0x1005e264, 0x1005e268, 0x1005e260
    chooseStateControl();
    switch (stateControl) {   // 0x1005e75c
    case STATECONTROL_TEXT:
        labelNumber = REGTEXT_STATE;   // 0x1005e7c8
        break;
    case STATECONTROL_USA:
        labelNumber = REGTEXT_STATES_USA;   // 0x1005e7c8
        break;
    case STATECONTROL_CANADA:
        labelNumber = REGTEXT_PROVINCES_CANADA;   // 0x1005e7c8
        rows = 0xd;
        break;
    }
    if (stateControl != STATECONTROL_TEXT) {   // 0x1005e75c
        copy = _wcsdup(text);
        stateRollout = rollout_create(screenSurface, x, y, 0,   // 0x1005e7b8, 0x1005e1b0
            text, regStrings->getEntry(labelNumber), true, false);   // 0x102955a8, 0x1005e7c8
        if (wcslen(copy) != 0)
            rollout_set_rows(stateRollout, rows, rollout_find(stateRollout, copy));   // 0x1005e7b8
        else
            rollout_set_rows(stateRollout, rows, 0);   // 0x1005e7b8
        free(copy);
    } else {
        createFormInputField(x, y, regStrings->getEntry(labelNumber)->getName(), &stateField, 0x40, text);   // 0x102955a8, 0x1005e7c8, 0x1005e7c4
    }
}
