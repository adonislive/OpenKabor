#include "Account.h"

// 0x10014db0 -- the state or province that was chosen or typed
const wchar_t * __cdecl getStateControlText()
{
    if (stateControl == STATECONTROL_TEXT)   // 0x1005e75c
        return stateField->text;   // 0x1005e7c4
    return rollout_get_value(stateRollout, stateRollout->selected);   // 0x1005e7b8
}
