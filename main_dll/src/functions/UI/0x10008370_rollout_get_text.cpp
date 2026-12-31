#include "UI.h"

// 0x10008370 -- the text that the rollout shows for a choice, counted from 0
wchar_t * __cdecl rollout_get_text(UIRollout *rollout, int index)
{
    int item = index;

    if (rollout->pairs)
        item = index * 2 + 1;
    return rollout->items->getItemByIndex(item);
}
