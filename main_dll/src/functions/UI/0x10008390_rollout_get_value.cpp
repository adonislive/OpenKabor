#include "UI.h"

// 0x10008390 -- returns the value of a choice; index is the choice's number, from 0. In a rollout without pairs the value is the text it shows
wchar_t * __cdecl rollout_get_value(UIRollout *rollout, int index)
{
    int item = index;

    if (rollout->pairs)
        item = index * 2;
    return rollout->items->getItemByIndex(item);
}
