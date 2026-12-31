#include <string.h>
#include "UI.h"

// 0x100083b0 -- the number of the choice with this text or value, capital and small letters alike; 0, the first, when there is none
unsigned int __cdecl rollout_find(UIRollout *rollout, const wchar_t *text)
{
    wchar_t *item;
    unsigned int i;

    item = rollout->items->getItemByIndex(0);
    for (i = 0; i < rollout->count; i++) {
        if (wcsicmp(item, text) == 0) {
            if (rollout->pairs)
                return i / 2;
            return i;
        }
        item = rollout->items->getNextItem();
    }
    return 0;
}
