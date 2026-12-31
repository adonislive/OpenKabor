#include <stdlib.h>
#include <string.h>
#include "UI.h"

// 0x10008190 rollout_create (the DLL's own name, from its error text) -- makes a rollout, closed, and draws it. flags: the UIPLACE_ words. selected is
// the text of the choice to begin with; with an empty or unknown one it is the first. With ownsItems rollout_destroy frees the items too
UIRollout * __cdecl rollout_create(UISurface *parent, int x, int y, int flags, const wchar_t *selected, RegisterEntry *items, bool pairs, bool ownsItems)
{
    UIRollout *rollout;
    int width, height;

    if (parent == 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_ROLL_TO_NULL]);   // 0x1007ff60
        return 0;
    }
    rollout = (UIRollout *)malloc(sizeof(UIRollout));
    if (rollout != 0) {
        memset(rollout, 0, sizeof(UIRollout));
        rollout->type = UIELEMENT_ROLLOUT;
        rollout->parent = parent;
        rollout->open = 0;
        rollout->items = items;
        rollout->count = items->size;
        rollout->rows = 0;
        rollout->pairs = pairs;
        rollout->ownsItems = ownsItems;
        if (wcslen(selected) == 0)
            rollout->selected = 0;
        else
            rollout->selected = rollout_find(rollout, selected);
        rollout->images[0] = surface_load_cached(L"rollout.bmp", 0x10);
        rollout->images[1] = surface_load_cached(L"rollout2.bmp", 0x10);
        width = rollout->images[0]->width;
        height = rollout->images[0]->height;
        if (flags & UIPLACE_CENTER_X)
            x = 0x140 - width / 2;
        if (flags & UIPLACE_CENTER_Y)
            y = 0xf0 - height / 2;
        if (flags & UIPLACE_BOTTOM) {
            if (y == 0)
                y = 0x1e0;
            y = y - 10 - height;
        }
        if (flags & UIPLACE_INDENT)
            x += 10;
        if (flags & UIPLACE_RIGHT) {
            if (x == 0)
                x = 0x280;
            x = x - 10 - width;
        }
        rollout->area.top = y;
        rollout->area.left = x;
        rollout->area.right = x + width;
        rollout->area.bottom = y + height;
        insertLinkedListNodeAfter(&parent->children, 0, rollout);
        element_draw(rollout);
    }
    return rollout;
}
