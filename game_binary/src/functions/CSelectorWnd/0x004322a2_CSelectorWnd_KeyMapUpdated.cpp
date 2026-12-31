#include "CXWnd.h"
#include "CSelectorWnd.h"
#include "CButtonWnd.h"

// 0x004322a2 CSelectorWnd_KeyMapUpdated
// thiscall, RET 0, loop 9 times setting key tooltips
// Mac: CSelectorWnd::KeyMapUpdated()

#include "EQMisc.h"   // g_PrimaryKeyMap, g_AlternateKeyMap
extern "C" int g_0x007cd84c[];  // primary key map
extern "C" int g_0x007cdc4c[];  // alternate key map



void CSelectorWnd::KeyMapUpdated()   // 0x004322a2
{
    int i = 0;
    int count = 9;
    do {
        CButtonWnd* button = ToggleButton[i];
        button->SetKeyTooltip(
            g_PrimaryKeyMap[KeyIndices[i]], g_AlternateKeyMap[KeyIndices[i]]);   // 0x007cd84c; 0x007cdc4c
        i++;
        count--;
    } while (count != 0);
}
