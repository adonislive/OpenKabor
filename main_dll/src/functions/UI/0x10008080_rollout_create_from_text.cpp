#include <string.h>
#include "UI.h"

// 0x10008080 -- makes a rollout from one text with ~ between the choices; count says how many. Only the first 0x3ff characters count. The rollout frees
// the choices itself
UIRollout * __cdecl rollout_create_from_text(UISurface *parent, int x, int y, int flags, const wchar_t *selected, int count, const wchar_t *text, bool pairs)
{
    wchar_t copy[0x400];
    RegisterEntry *items;
    wchar_t *item;
    int i;

    items = new RegisterEntry(emptyWideText, count);   // 0x1005e12c
    memset(copy, 0, sizeof(copy));
    wcsncpy(copy, text, 0x3ff);
    item = wcstok(copy, L"~");
    for (i = 0; i < count; i++) {
        items->addItemToList(item);
        item = wcstok(0, L"~");
    }
    return rollout_create(parent, x, y, flags, selected, items, pairs, true);
}
