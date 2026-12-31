#include "Account.h"

// 0x10014de0 -- sets stateControl by the country chosen: Canada, the USA or another
void __cdecl chooseStateControl()
{
    if (wcsicmp(rollout_get_value(countryRollout, countryRollout->selected), eqText.strings[SISATEXT_CANADA]) == 0)   // 0x1005e7bc, 0x1007ff60
        stateControl = STATECONTROL_CANADA;   // 0x1005e75c
    else if (wcsicmp(rollout_get_value(countryRollout, countryRollout->selected), eqText.strings[SISATEXT_USA]) == 0)   // 0x1005e7bc, 0x1007ff60
        stateControl = STATECONTROL_USA;   // 0x1005e75c
    else
        stateControl = STATECONTROL_TEXT;   // 0x1005e75c
}
