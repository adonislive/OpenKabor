
// 0x0042b21d COptionsWnd_AddKeyboardAssignment
// Our earlier name: InitKeyBind. It stores one key binding's name (a string-table id) and category in KeyMaps[index].
// AddKeyboardAssignment(int, int, int) is MMOBUGS's name for this address (eqgame.h: COptionsWnd__AddKeyboardAssignment 0x42B21D; Zeal's comment at
// 0x42B21D gives its arguments: the COptionsWnd, the command, the string id, the category); the Mac and PPC builds have no such function.
// InitKeyBind is Zeal's call handle for this address (game_functions.h:52-53), named for Zeal's own use. Like Zeal's
// IsPlayerABardAndSingingASong for IsBardSongPlaying 0x0040a74a, a handle is not Zeal's name for the member, so MMOBUGS's
// name stands; it also says what the function does (one assignment stored in KeyMaps[index]).
// thiscall, 3 stack params, RET 0xC

#include "StringTable.h"
#include "CXStr.h"


#include "COptionsWnd.h"
void COptionsWnd::AddKeyboardAssignment(int index, int stringId, int value)   // 0x0042b21d
{
    if (index < 0 || index >= 256)
        return;
    char* str = g_pStringTable->getString(stringId, 0); // 0x007f9490; 0x00550efe
    KeyMaps[index].name.operator=(str); // 0x00576190
    KeyMaps[index].category = value;
}
